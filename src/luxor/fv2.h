#pragma once

#include <math.h>

struct fv2_t {
  float x;
  float y;
};

struct BSpline2 
{
  fv2_t position;


  void set(const fv2_t& position, const fv2_t&, const fv2_t&, const fv2_t&)
  {
    this->position = position;
  }
};

namespace fv2 {
  static float mag(const fv2_t& vec2)
  {
    return sqrtf((vec2.x * vec2.x) + (vec2.y * vec2.y));
  }
  static float distance(const fv2_t& a, const fv2_t& b)
  {
    fv2_t tmp;
    tmp.x = a.x - b.x;
    tmp.y = a.y - b.y;
    return mag(tmp);
  }
  static float normalize(fv2_t& result, const fv2_t& vec2)
  {
    float magnitude = mag(vec2);
    if(magnitude == 0.f)
    {
      result.x = 0.f;
      result.y = 0.f;
    }
    else
    {
      result.x = vec2.x / magnitude;
      result.y = vec2.y / magnitude;
    }
    return magnitude;
  }
  static void direction(fv2_t& result, const fv2_t& a, const fv2_t& b)
  {
    fv2_t tmp;
    tmp.x = a.x - b.x;
    tmp.y = a.y - b.y;
    normalize(result, tmp);
  }
};