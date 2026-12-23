#include "performance_gatherer.hpp"
#include "nvutils/file_operations.hpp"
#include "nvutils/logger.hpp"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace animatedclusters {
float get_gpu_time(const char* section, nvutils::ProfilerTimeline* timeline)
{
  nvutils::ProfilerTimeline::TimerInfo info;
  std::string                          apiName;
  if(timeline->getFrameTimerInfo(section, info, apiName) && info.numAveraged > 0)
    return float(info.gpu.last / 1000.0);  // µs -> ms
  return 0.0f;
}

void performance_gatherer::start(const std::string& renderer_name)
{
  m_forRenderer = renderer_name;
  m_frameData.clear();
  m_frameData.reserve(std::max(m_numFramesToCollect, 0));
  m_stepFrames      = 0;
  m_warmupRemaining = m_warmupFrames;
  m_isCollecting    = true;
}

void performance_gatherer::stop()
{
  m_isCollecting = false;
  m_stepFrames   = 0;
  m_frameData.clear();
}

void performance_gatherer::pause()
{
  m_isCollecting = false;
}


void performance_gatherer::export_data()
{
  // gets time as a string
  auto               t  = std::time(nullptr);
  auto               tm = *std::localtime(&t);
  std::ostringstream oss;
  oss << std::put_time(&tm, "%H:%M:%S");
  auto str = oss.str();
  str += m_forRenderer + ".csv";

  // export the csv when collection is done

  auto path = nvutils::getExecutablePath().parent_path() / std::filesystem::path(str);

  std::ofstream file(path);
  if(!file.is_open())
  {
    LOGE("Failed ot open the path %s", path.string().c_str());
    return;
  }

  file << "frame,sceneCopies,buildTime,traceTime,memoryConsumption,triangleCount,clusterCount,blasCount\n";
  for(size_t i = 0; i < m_frameData.size(); i++)
  {
    const frame_data& f = m_frameData[i];
    file << i << "," << f.sceneCopies << "," << f.buildTime << "," << f.traceTime << "," << f.memoryConsumption << ","
         << f.triangleCount << "," << f.clusterCount << "," << f.blasCount << "\n";
  }

  LOGI("Exported data to path %s", path.string().c_str());
}

void performance_gatherer::collect_frame(const frame_data& frame)
{
  if(!m_isCollecting)
    return;

  // results still belong to an older configuration or the renderer just got rebuilt
  if(m_warmupRemaining > 0)
  {
    m_warmupRemaining--;
    return;
  }

  // waiting for the scene to be changed via next_step()
  if(is_step_complete())
    return;

  m_frameData.push_back(frame);
  m_stepFrames++;

  if(int(m_frameData.size()) >= m_numFramesToCollect)
  {
    export_data();
    m_isCollecting = false;
  }
}

bool performance_gatherer::is_step_complete() const
{
  return m_isCollecting && m_stepFrames >= std::max(m_framesPerStep, 1);
}

void performance_gatherer::next_step()
{
  m_stepFrames      = 0;
  m_warmupRemaining = m_warmupFrames;
}

void performance_gatherer::notify_renderer_changed()
{
  m_warmupRemaining = m_warmupFrames;
}

bool performance_gatherer::is_running() const
{
  return m_isCollecting;
}

bool performance_gatherer::is_warming_up() const
{
  return m_isCollecting && m_warmupRemaining > 0;
}

float performance_gatherer::progress() const
{
  return m_numFramesToCollect > 0 ? float(m_frameData.size()) / float(m_numFramesToCollect) : 0.0f;
}

bool performance_gatherer::is_ready_to_show() const
{
  return !m_isCollecting && m_numFramesToCollect > 0 && int(m_frameData.size()) >= m_numFramesToCollect;
}

int& performance_gatherer::get_num_frames_to_collect()
{
  return m_numFramesToCollect;
}

int& performance_gatherer::get_frames_per_step()
{
  return m_framesPerStep;
}

int& performance_gatherer::get_warmup_frames()
{
  return m_warmupFrames;
}

int performance_gatherer::get_num_collected_frames() const
{
  return int(m_frameData.size());
}

int performance_gatherer::get_num_step_frames() const
{
  return m_stepFrames;
}


}  // namespace animatedclusters
