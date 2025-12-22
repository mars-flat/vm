export module subject;

#ifdef __INTELLISENSE__
#include <vector>

#include "observer.cc"
#else
import <vector>;

import observer;
#endif

/**
 * Subject in the Observer pattern.
 * 
 * notifyObservers() and notifyResize() are public
 * to avoid circular dependencies with CommandInvoker. 
 * 
 * A better design should be to friend CommandInvoker if circular dependencies were easier.
 */
export class Subject {
    std::vector<Observer*> observers;
public:
    void notifyObservers();
    void notifyResize(int lines, int cols);
    void attachObserver(Observer* obs);
    void detachObserver(Observer* obs);
};
