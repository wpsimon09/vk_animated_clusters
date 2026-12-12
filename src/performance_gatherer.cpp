#include "performance_gatherer.hpp"

namespace animatedclusters {
performance_gatherer::performance_gatherer()
    : m_forRenderer("not set")
{
}

performance_gatherer::performance_gatherer(const std::string& renderer_name)
    : m_forRenderer(renderer_name)
{
}
void performance_gatherer::start()
{
  m_isCollecting    = true;
  m_collectedFrames = 0;
}

void performance_gatherer::stop()
{
  m_isCollecting    = false;
  m_collectedFrames = 0;
  m_frameData       = {};
}
void performance_gatherer::pause()
{
  m_isCollecting = false;
}

void performance_gatherer::next_frame()
{
  m_collectedFrames++;
}

void performance_gatherer::export_data(ExportType& exportType, std::filesystem::path& path) {}

void performance_gatherer::collect_build_time(int frame, float value) {}
void performance_gatherer::collect_trace_time(int frame, float value) {}
void performance_gatherer::collect_memory_consumption(int frame, float value) {}

bool performance_gatherer::is_running()
{
  return m_isCollecting;
}
float performance_gatherer::progress()
{
  return float(m_collectedFrames) / m_numFramesToCollet;
}

int& performance_gatherer::get_num_frames_to_collect()
{
  return m_numFramesToCollet;
}

const int performance_gatherer::get_num_collected_frames()
{
  return m_collectedFrames;
}


}  // namespace animatedclusters