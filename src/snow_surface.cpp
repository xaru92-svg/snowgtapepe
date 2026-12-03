#include "snow_surface.h"
#include <algorithm>
#include <cmath>
#include <cstddef>

namespace wc {
bool SnowSurface::Initialize(const SnowSurfaceSettings& s) {
    if (s.width < 16 || s.height < 16 || s.width > 1024 || s.height > 1024 ||
        s.cellSize <= 0.05f || s.cellSize > 4.0f) return false;
    width_ = s.width;
    height_ = s.height;
    cellSize_ = s.cellSize;
    initialDepth_ = std::clamp(s.initialDepth, 0.0f, 1.0f);
    refillRate_ = std::max(0.0f, s.refillPerSecond);
    maxDistance_ = std::max(1.0f, s.trackMaxDistance);
    cells_.assign(static_cast<std::size_t>(width_) * height_,
                  SnowCell{initialDepth_, 0.0f, 0.0f});
    originX_ = -0.5f * width_ * cellSize_;
    originY_ = -0.5f * height_ * cellSize_;
    initialized_ = true;
    return true;
}

void SnowSurface::Reset(float centerX, float centerY) {
    if (!initialized_) return;
    originX_ = centerX - 0.5f * width_ * cellSize_;
    originY_ = centerY - 0.5f * height_ * cellSize_;
    std::fill(cells_.begin(), cells_.end(), SnowCell{initialDepth_, 0.0f, 0.0f});
}

bool SnowSurface::WorldToCell(float x, float y, int& cx, int& cy) const {
    if (!initialized_) return false;
    const float fx = (x - originX_) / cellSize_;
    const float fy = (y - originY_) / cellSize_;
    if (fx < 0.0f || fy < 0.0f || fx >= width_ || fy >= height_) return false;
    cx = static_cast<int>(fx);
    cy = static_cast<int>(fy);
    return true;
}

void SnowSurface::Update(float dt, float snowfallStrength) {
    if (!initialized_ || dt <= 0.0f) return;
    dt = std::min(dt, 0.25f);
    const float refill = refillRate_ * dt * std::clamp(snowfallStrength, 0.0f, 1.0f);
    for (auto& c : cells_) {
        c.depth = std::min(initialDepth_, c.depth + refill);
        c.compaction = std::max(0.0f, c.compaction - dt * 0.003f);
        c.wetness = std::max(0.0f, c.wetness - dt * 0.01f);
    }
}

void SnowSurface::StampDisc(float x, float y, float radius, float strength, float compaction) {
    if (!initialized_ || radius <= 0.0f) return;
    const int minX = std::max(0, static_cast<int>(std::floor((x-radius-originX_)/cellSize_)));
    const int minY = std::max(0, static_cast<int>(std::floor((y-radius-originY_)/cellSize_)));
    const int maxX = std::min(width_-1, static_cast<int>(std::floor((x+radius-originX_)/cellSize_)));
    const int maxY = std::min(height_-1, static_cast<int>(std::floor((y+radius-originY_)/cellSize_)));
    if (maxX < minX || maxY < minY) return;
    const float r2 = radius * radius;
    strength = std::clamp(strength, 0.0f, 1.0f);
    for (int iy=minY; iy<=maxY; ++iy) {
        for (int ix=minX; ix<=maxX; ++ix) {
            const float wx = originX_ + (ix+0.5f)*cellSize_;
            const float wy = originY_ + (iy+0.5f)*cellSize_;
            const float dx=wx-x, dy=wy-y, d2=dx*dx+dy*dy;
            if (d2 > r2) continue;
            const float amount = strength * (1.0f-std::sqrt(d2)/radius);
            auto& c = cells_[static_cast<std::size_t>(iy)*width_+ix];
            c.depth = std::max(0.0f, c.depth-amount);
            c.compaction = std::min(1.0f, c.compaction+amount*compaction);
        }
    }
}

bool SnowSurface::StampFoot(float x, float y, float radius, float strength) {
    int cx, cy;
    if (!WorldToCell(x,y,cx,cy)) return false;
    StampDisc(x,y,radius,strength,1.0f);
    return true;
}

bool SnowSurface::StampTireSegment(float x1,float y1,float x2,float y2,
                                   float halfWidth,float strength) {
    if (!initialized_ || halfWidth<=0.0f) return false;
    const float dx=x2-x1, dy=y2-y1;
    const float length=std::sqrt(dx*dx+dy*dy);
    if (length>maxDistance_) return false;
    const int steps=std::max(1,static_cast<int>(std::ceil(length/(cellSize_*0.5f))));
    for (int i=0;i<=steps;++i) {
        const float t=static_cast<float>(i)/steps;
        StampDisc(x1+dx*t,y1+dy*t,halfWidth,strength,0.85f);
    }
    return true;
}

bool SnowSurface::Sample(float x,float y,SnowCell& out) const {
    int cx,cy;
    if (!WorldToCell(x,y,cx,cy)) return false;
    out=cells_[static_cast<std::size_t>(cy)*width_+cx];
    return true;
}

float SnowSurface::GetCoverage01(float x,float y) const {
    SnowCell c;
    if (!Sample(x,y,c)) return 0.0f;
    return initialDepth_>0.0f ? std::clamp(c.depth/initialDepth_,0.0f,1.0f) : 0.0f;
}
bool SnowSurface::IsInitialized() const noexcept { return initialized_; }
}
