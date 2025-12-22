export module status_view;

#ifdef __INTELLISENSE__
#include "view.cc"
#else
import view;
#endif


/**
 * The status view displays status information at the bottom of the screen,
 * such as the current mode, file name, and cursor position.
 * 
 * It is also used to display the current input in command/search mode.
 */
export class StatusView : public View {
    void drawStatus();
public:
    using View::View;
    void render() override;
    void resize(int lines, int cols) override;
};