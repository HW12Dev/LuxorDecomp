#pragma once

#include "object.h"

class phyResolver : public Allocator<phyResolver, MEMORY_BANK_UI> {
public:
  virtual void buildCollisionDatabase() = 0;


  int unknown[12];
};