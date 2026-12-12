#pragma once

#include <filesystem>
#include <array>
namespace animatedclusters {


enum class ExportType
{
  Text,
  Csv
};

struct frame_data
{
  float buildTime;
  float traceTime;
  float memoryConsumption;

  int triangleCount;
  int clusterCount;
  int blasCount;
};

constexpr int collect_frames = 1000;

class performance_gatherer
{
public:
  performance_gatherer();
  performance_gatherer(const std::string& renderer_name);

  void start();
  void stop();
  void pause();

  void next_frame();

  void export_data(ExportType& exportType, std::filesystem::path& path);

  void collect_build_time(int frame, float value);
  void collect_trace_time(int frame, float value);
  void collect_memory_consumption(int frame, float value);

  void collect_scene_statistics(int triangle_count, int cluster_count, int blas_count);

  bool  is_running();
  float progress();

  //-------------------------------------------------
  // Getters for UI;
  int& get_num_frames_to_collect();

  const int get_num_collected_frames();

private:
  bool                                   m_isCollecting      = false;
  int                                    m_collectedFrames   = 0;
  int                                    m_numFramesToCollet = collect_frames;
  std::array<frame_data, collect_frames> m_frameData;
  std::string                            m_forRenderer = "";
};
}  // namespace animatedclusters