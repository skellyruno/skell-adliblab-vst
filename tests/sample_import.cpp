#include "../Source/dsp/SampleImport.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>

#define CHECK(condition) do { if (!(condition)) { \
 std::cerr << "sample import check failed at line " << __LINE__ << ": " #condition "\n"; \
 return EXIT_FAILURE; \
} } while (false)

int main() {
 const std::array<float, 3> original{0.25f, 1.f, -1.f};
 const auto sample = [&](double position) {
  const auto tap = adlib::sampleImportTap(static_cast<int>(original.size()), position);
  return original[tap.first] + tap.fraction * (original[tap.second] - original[tap.first]);
 };
 // 22.05 → 44.1 kHz: six destination frames, last position is 2.5.
 CHECK(sample(2.5) == -1.f);
 CHECK(sample(2.0) == -1.f);
 CHECK(sample(1.5) == 0.f);
 CHECK(sample(0.0) == 0.25f);
 // The shortest accepted clip is two frames.
 const auto shortTail = adlib::sampleImportTap(2, 1.5);
 CHECK(shortTail.first == 0 && shortTail.second == 1 && shortTail.fraction == 1.f);

 for (const double rate : {8000., 22050., 32000., 44100., 48000., 96000., 192000.}) {
  for (int frames : {2, 3, 17, 1024}) {
   const int outputFrames = std::max(2, static_cast<int>(std::round(frames * 44100. / rate)));
   double previousPosition = -1.;
   for (int i = 0; i < outputFrames; ++i) {
    const auto tap = adlib::sampleImportTap(frames, i * rate / 44100.);
    CHECK(tap.first >= 0 && tap.second == tap.first + 1 && tap.second < frames);
    CHECK(tap.fraction >= 0.f && tap.fraction <= 1.f);
    const auto sampledPosition = tap.first + static_cast<double>(tap.fraction);
    CHECK(sampledPosition >= previousPosition && sampledPosition <= frames - 1);
    previousPosition = sampledPosition;
   }
  }
 }
 std::cout << "Sample import endpoints, short clips and seven source rates passed\n";
}
