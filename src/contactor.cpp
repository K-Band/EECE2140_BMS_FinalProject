// contactor.cpp - simulated contactor that connects the pack to the load/charger (Drew)
#include "contactor.h"
 
// Contactor (Drew): Creates a contactor in the closed (connected) state.
Contactor::Contactor() : closed(true) {}
 
// Contactor (Drew): Opens the contactor, disconnecting the load and charger.
void Contactor::open() {
    closed = false;
}
 
// Contactor (Drew): Closes the contactor, reconnecting the pack.
void Contactor::close() {
    closed = true;
}
 
// Contactor (Drew): Returns true if the pack is connected.
bool Contactor::isClosed() const {
    return closed;
}
