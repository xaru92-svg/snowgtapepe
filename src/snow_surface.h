#pragma once
#include <cstdint>
#include <vector>

namespace wc {
enum class TrackKind : std::uint8_t { Foot = 0, Tire = 1 };

struct SnowCell {
    float depth = 1.0f;
    float compaction = 0.0f;
    float wetness = 0.0f;
};

struct SnowSurfaceSettings {
    int width = 128;
    int height = 128;
    float cellSize = 0.5f;
    float initialDepth = 0.60f;
    float refillPerSecond = 0.012f;
    float trackMaxDistance = 60.0f;
};

class SnowSurface {
public:
    bool Initialize(const SnowSurfaceSettings& settings);
    void Reset(float centerX, float centerY);
    void Update(float deltaSeconds, float snowfallStrength);
    bool StampFoot(float worldX, float worldY, float radius, float strength);
    bool StampTireSegment(float x1, float y1, float x2, float y2,
                          float halfWidth, float strength);
    bool Sample(float worldX, float worldY, SnowCell& out) const;
    float GetCoverage01(float worldX, float worldY) const;
    bool IsInitialized() const noexcept;

private:
    bool WorldToCell(float x, float y, int& cx, int& cy) const;
    void StampDisc(float x, float y, float radius, float strength, float compaction);
    int width_ = 0;
    int height_ = 0;
    float cellSize_ = 0.5f;
    float originX_ = 0.0f;
    float originY_ = 0.0f;
    float initialDepth_ = 0.60f;
    float refillRate_ = 0.012f;
    float maxDistance_ = 60.0f;
    bool initialized_ = false;
    std::vector<SnowCell> cells_;
};
}
