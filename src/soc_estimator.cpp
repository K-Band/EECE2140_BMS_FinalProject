// soc_estimator.cpp - coulomb-counting SOC estimator with simulated sensor noise and offset (Drew)
#include "soc_estimator.h"
 
// SocEstimator (Drew): Stores capacity and sensor noise/offset; seeds the random generator.
SocEstimator::SocEstimator(double capAh, double noiseAmps, double offsetAmps, unsigned int seed)
    : estimatedSOC(1.0),
      capacityAh(capAh),
      noiseLevel(noiseAmps),
      sensorOffset(offsetAmps),
      rng(seed) {}
 
// SocEstimator (Drew): Measures current with noise and offset, then counts coulombs.
void SocEstimator::update(double trueCurrent, double dt) {
    if (capacityAh <= 0.0) {
        return;
    }
 
    // Simulated current sensor: true value + fixed offset + random noise
    double noise = 0.0;
    if (noiseLevel > 0.0) {
        std::normal_distribution<double> dist(0.0, noiseLevel);
        noise = dist(rng);
    }
    double measuredCurrent = trueCurrent + sensorOffset + noise;
 
    // Coulomb counting: I * dt is amp-seconds; divide by 3600 for amp-hours
    double deltaAh = measuredCurrent * dt / 3600.0;
    estimatedSOC -= deltaAh / capacityAh;  // discharge (positive) lowers SOC
 
    if (estimatedSOC > 1.0) estimatedSOC = 1.0;
    if (estimatedSOC < 0.0) estimatedSOC = 0.0;
}
 
// SocEstimator (Drew): Returns the estimated SOC (0.0-1.0).
double SocEstimator::getEstimate() const {
    return estimatedSOC;
}
 
// SocEstimator (Drew): Returns estimated SOC minus true SOC.
double SocEstimator::getError(double trueSOC) const {
    return estimatedSOC - trueSOC;
}
 
// SocEstimator (Drew): Restarts the estimate at the given SOC.
void SocEstimator::reset(double startSOC) {
    if (startSOC > 1.0) startSOC = 1.0;
    if (startSOC < 0.0) startSOC = 0.0;
    estimatedSOC = startSOC;
}

// SocEstimator (Drew): Sets the capacity used for coulomb counting (ignored if not positive).
void SocEstimator::setCapacity(double capAh) {
    if (capAh > 0.0) capacityAh = capAh;
}
