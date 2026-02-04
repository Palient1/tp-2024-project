#ifndef MAGICTORIO_MAGICTORIO_MAPSAMPLES_H_
#define MAGICTORIO_MAGICTORIO_MAPSAMPLES_H_
#include <unordered_map>
#include <vector>
#include <cstdint>

enum MapSamples {
  DefaultMap
};

extern std::unordered_map<MapSamples, std::vector<uint8_t>> mapSamples;

#endif //MAGICTORIO_MAGICTORIO_MAPSAMPLES_H_
