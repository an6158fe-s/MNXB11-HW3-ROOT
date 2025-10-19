#include "Particle.h"
#include "TMath.h"
// default constructor - ROOT needs the default one where everything is set to 0
ClassImp(Particle)

Particle::Particle() :
  // initialize all members to null
  px(0), py(0), pz(0), fVar(0)
{
}

// another constructor
Particle::Particle(Int_t variable) :
  px(0), py(0), pz(0), fVar(variable)
{
}
// destructor
Particle::~Particle() {}

Double_t Particle::P() const {
  return TMath::Sqrt(px*px + py*py + pz*pz);
}
