// thermal_log.cpp: CAS-R1, session 06
//
// READ-ONLY. Subscribes to rt/lowstate and, every 2 s for a set duration,
// writes one CSV row per live joint slot:
//   t, slot, q, dq, tau, temperature[0], temperature[1], mode, motorstate, vol
// q in degrees, dq in deg/s, tau is tau_est (N*m), temperatures in deg C.
// IMU roll/pitch is printed once at start to confirm posture.
//
// No publisher, no LowCmd_, no mode or motion-switcher calls. It cannot move
// anything.
//
// Usage (on the Jetson):  ./thermal_log eth10 out.csv [seconds=600] [period=2]

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <unistd.h>

#include <unitree/idl/hg/LowState_.hpp>
#include <unitree/robot/channel/channel_subscriber.hpp>

using namespace unitree::robot;
using unitree_hg::msg::dds_::LowState_;

static const double R2D = 180.0 / M_PI;
static const int kSlots[] = {0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12,
                             13, 15, 16, 17, 18, 19, 22, 23, 24, 25, 26, 29, 30};

int main(int argc, char **argv) {
  if (argc < 3) {
    std::fprintf(stderr, "usage: %s <iface> <out.csv> [seconds] [period]\n", argv[0]);
    return 1;
  }
  int seconds = argc > 3 ? std::atoi(argv[3]) : 600;
  int period = argc > 4 ? std::atoi(argv[4]) : 2;
  ChannelFactory::Instance()->Init(0, argv[1]);

  std::mutex mu;
  LowState_ last;
  std::atomic<long> count{0};
  ChannelSubscriber<LowState_> sub("rt/lowstate");
  sub.InitChannel(
      [&](const void *msg) {
        std::lock_guard<std::mutex> lk(mu);
        last = *static_cast<const LowState_ *>(msg);
        count++;
      },
      1);

  for (int i = 0; i < 30 && count == 0; i++) usleep(100000);
  if (count == 0) {
    std::printf("no lowstate\n");
    return 2;
  }

  FILE *f = std::fopen(argv[2], "w");
  if (!f) return 3;
  std::fprintf(f, "t,slot,q,dq,tau,temp0,temp1,mode,motorstate,vol\n");
  {
    std::lock_guard<std::mutex> lk(mu);
    const auto &imu = last.imu_state();
    std::printf("posture roll=%.1f pitch=%.1f\n", imu.rpy()[0] * R2D,
                imu.rpy()[1] * R2D);
  }

  for (int t = 0; t <= seconds; t += period) {
    LowState_ s;
    {
      std::lock_guard<std::mutex> lk(mu);
      s = last;
    }
    for (int k : kSlots) {
      const auto &m = s.motor_state()[k];
      std::fprintf(f, "%d,%d,%.2f,%.2f,%.3f,%d,%d,%d,%u,%.2f\n", t, k, m.q() * R2D,
                   m.dq() * R2D, m.tau_est(), m.temperature()[0],
                   m.temperature()[1], m.mode(), m.motorstate(), m.vol());
    }
    std::fflush(f);
    const auto &h = s.motor_state()[30];
    std::printf("t=%3d s30 q=%.2f tau=%.3f temp=%d/%d ms=%u\n", t, h.q() * R2D,
                h.tau_est(), h.temperature()[0], h.temperature()[1], h.motorstate());
    std::fflush(stdout);
    if (t + period <= seconds) sleep(period);
  }
  std::fclose(f);
  return 0;
}
