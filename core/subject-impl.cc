module subject;

#ifdef __INTELLISENSE__
#include "subject.cc"

#include "observer.cc"

#include <vector>
#else
import <vector>;

import observer;
#endif

void Subject::notifyObservers() {
    for (auto* obs: observers) obs->update();
}

void Subject::notifyResize(int lines, int cols) {
    for (auto* obs: observers) obs->resize(lines, cols);
}

void Subject::attachObserver(Observer* obs) {
    observers.emplace_back(obs);
}

void Subject::detachObserver(Observer *obs) {
    for (auto it = observers.begin(); it != observers.end(); ++it) {
        if (*it == obs) {
            observers.erase(it);
            return;
        }
    }
}
