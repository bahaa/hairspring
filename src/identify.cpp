#include <HomeSpan.h>

#include "identify.h"

Identify::Identify() {
    identify = new Characteristic::Identify();
};

bool Identify::update() {

    if (identify->updated()) {
        // TODO
    }

    return true;
}
