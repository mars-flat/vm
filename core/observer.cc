export module observer;


export class Observer {
public:
    virtual void update() = 0;
    virtual void resize(int lines, int cols) {}
    virtual ~Observer() = default;
};
