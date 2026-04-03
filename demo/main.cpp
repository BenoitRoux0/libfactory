#include <Factory.hpp>
#include <print>

class ILogger: public Singleton {
public:
    virtual void    write(const std::string& msg) = 0;
    virtual void    writeNumber(size_t num) = 0;
};

class Logger: public ILogger {
public:
    void    write(const std::string& msg) {
        std::print("log: {0}\n", msg);
    }

    void    writeNumber(size_t num) {
        std::print("log: num: {0}\n", num);
    }

    Logger(): ILogger()
    {

    };
};

class ICounter: public IClonable
{
public:
    virtual void   increment() = 0;
    virtual void   logValue() = 0;
    virtual ICounter*   clone() = 0;
};

class Counter: public ICounter
{
public:
    [[=injected{}]]
    ILogger* logger;

    void increment() override {
        ++_value;
    }

    void logValue() override {
        logger->writeNumber(_value);
    }

    ICounter* clone() {
        auto* clone = new Counter();

        *clone = *this;

        return clone;
    }

private:
    size_t _value = 0;
};

class Controller {
public:
    [[=injected{}]]
    ICounter*    counter;

    void increment() {
        counter->increment();
    }

    void logCount() {
        counter->logValue();
    }
};

int main()
{
    Factory factory;

    factory.addSingleton<ILogger, Logger>();
    factory.addScoped<ICounter, Counter>();

    Controller* controllerA = factory.create<Controller>();
    Controller* controllerB = factory.create<Controller>();

    controllerA->logCount();
    controllerA->increment();
    controllerA->logCount();
    controllerB->logCount();

    return 0;
}
