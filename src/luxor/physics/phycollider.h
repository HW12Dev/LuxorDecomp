#pragma once

#include "object.h"

class phyMover;

struct _physicsData_s;
struct _phyCollision_s;
struct _phyTrace_s;

enum e_CollisionType {};

class phyCollider : public Allocator<phyCollider, MEMORY_BANK_MAIN> {
public:
  virtual void nothing() {}
//  virtual void updateCollider(unsigned int, float);
//  virtual void collide(phyMover*);
//  virtual void processCollisionResponse(phyMover*, e_CollisionType, int) = 0;
//  virtual void createCollisionEntities() = 0;
//  virtual void specialCollisionResponse(phyMover*, _physicsData_s*, _phyCollision_s*);
//  virtual void testInsideSphere(phyMover*);
//  virtual void trace(int, const float*, float, const float*, float);
//  virtual void setChildMover(phyMover*);
//  virtual phyMover* getChildMover();
//  virtual void getParentPosition(float*);
//  virtual void getChildOffset(float*);
//  virtual const char* getColliderName() = 0;
//protected:
//  virtual void renderPhysics(int,int);
//  virtual void _allocateCollisionEntities(int,int);
//  virtual void _phyTraceTest(int);
//  virtual void _phyTrace(const float*, float, const float*, float);
//  virtual void _phyTraceResponse(int, _phyTrace_s*);
  
  int unknown[15];

};