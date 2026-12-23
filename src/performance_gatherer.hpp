#pragma once

#include "nvutils/profiler.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace animatedclusters {

struct frame_data
{
  int sceneCopies;

  float buildTime;
  float traceTime;
  float memoryConsumption;

  uint64_t triangleCount;
  uint64_t clusterCount;
  int      blasCount;
};

constexpr int collect_frames = 1000;

float get_gpu_time(const char* name, nvutils::ProfilerTimeline* timeline);

// Collects per-frame statistics while the scene grows step by step.
//
// Collection is split into steps: each step records `framesPerStep` frames at one scene copy count.
// When a step is complete, the owner (the UI) changes the scene and calls next_step().
// After next_step() and after every renderer (re)creation, `warmupFrames` frames are skipped, so
// timer/readback results that still belong to the previous configuration (frames in flight),
// the initial acceleration structure build and GPU clock ramp-up are not recorded.
class performance_gatherer
{
public:
  void start(const std::string& renderer_name);
  void stop();
  void pause();

  void export_data();

  void collect_frame(const frame_data& data);

  // the current step has all its frames, the scene should be changed and next_step() called
  bool is_step_complete() const;
  void next_step();
  // call whenever the renderer was (re)created, restarts the warm-up
  void notify_renderer_changed();

  bool  is_running() const;
  bool  is_warming_up() const;
  float progress() const;
  bool  is_ready_to_show() const;

  //-------------------------------------------------
  // Getters for UI;
  int& get_num_frames_to_collect();
  int& get_frames_per_step();
  int& get_warmup_frames();

  int get_num_collected_frames() const;
  int get_num_step_frames() const;

private:
  bool                    m_isCollecting       = false;
  int                     m_numFramesToCollect = collect_frames;
  int                     m_framesPerStep      = 100;
  int                     m_warmupFrames       = 30;
  int                     m_warmupRemaining    = 0;
  int                     m_stepFrames         = 0;
  std::vector<frame_data> m_frameData;
  std::string             m_forRenderer = "not set";
};
}  // namespace animatedclusters
