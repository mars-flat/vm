module;
#include <ncurses.h>
export module view;

#ifdef __INTELLISENSE__
#include "../core/observer.cc"
#include "../models/model.cc"
#else
import observer;
import model;
#endif

/**
 * The base class for all views.
 * 
 * Each view manages its own ncurses window and is responsible for rendering
 * its content based on the model's state.
 * 
 * Each view observes the model for changes and re-renders itself when updated.
 */
export class View : public Observer {
protected:
    Model& model;
    WINDOW* win;
    int windowLines, windowColumns;
    int topmostLine, leftmostColumn;
    void resizeWindow(int windowLines, int windowColumns, int topMostLine, int leftMostCol);
public:
    View(int windowLines, int windowColumns, int topMostLine, int leftMostCol, Model& m);

    ~View() override;
    void update() override final;
    void resize(int lines, int cols) override {}

    virtual void render() = 0;
};