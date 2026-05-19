#include "Environment.h"
#include "Human.h"

// Apply environment effect to a human
void Environment::applyEffect(Human* target) {
    if (target == nullptr || !target->checkIfAlive()) {
        return;
    }
    
    // Effects are handled in GameManager for better control
    // This function exists for extensibility
}