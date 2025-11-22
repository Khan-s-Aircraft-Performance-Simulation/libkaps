#ifndef LIBKAPS_H
#define LIBKAPS_H

#include <cstdint>
#include <string>
#include <vector>

struct Plane {
  enum class EngineType : uint32_t {
    propeller = 14'000,
    turboprop = 25'000,
    turbofan = 41'000
  };

  uint8_t engine_n;
  EngineType engineType;
  uint64_t weight_N;

  double wingArea_m2;
  double wingSpan_m2;
  double liftCoefficient;
  double dragCoefficient;
  double camberCoefficient;
  double enginePower_hpPerEngine;
  double climbPitch_deg;

  std::string name;
};

enum class Phase : uint8_t {
  ground,
  takeoff,
  climbing,
  cruising,
  descent,
  landing
};

struct Context {
  Phase phase;
  uint8_t flapSetting;

  uint64_t time_s;

  double altitude_;
  double v_kts;
  double rateOfClimb_fpm;
  double thrust_N;
  double drag_N;
  double lift_N;
};

///
/// \brief simulationStep Step 1 deltatime forward from previous
/// \param begin First tick at t=0
/// \param end Last tick that has been calculated + 1
/// \param tick Next tick to calculate
/// \param plane Plane stats
/// \param currPhase Current phase of flight. Ground, Takeoff, Climbing,
/// Cruising, Descent, Landing
/// \param time_s Current time of the tick
/// \param deltaTime_s Time between ticks
/// \param sampleInterval Idk what this is used for, but I'll just include just
/// in case it's needed
/// \return <0 if there's an error, >= 0 if there is no error
///
int simulationStep(std::vector<Context>::const_iterator begin,
                   std::vector<Context>::const_iterator end,
                   std::vector<Context>::iterator tick, const Plane& plane,
                   const Phase currPhase, const uint64_t time_s,
                   const uint64_t deltaTime_s, const uint64_t sampleInterval);

#endif  // LIBKAPS_H
