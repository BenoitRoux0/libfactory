#include <Factory.hpp>
#include <print>

class ILogger : public stackixx::Singleton {
public:
	virtual void write(const std::string& msg) = 0;
	virtual void writeNumber(size_t num) = 0;
};

class Logger : public ILogger {
public:
	void write(const std::string& msg) { std::print("log: {0}\n", msg); }

	void writeNumber(size_t num) { std::print("log: num: {0}\n", num); }

	friend stackixx::Factory;
};

class ICounter : public stackixx::IClonable {
public:
	virtual void increment() = 0;
	virtual void logValue() = 0;
};

class Counter : public ICounter {
public:
	void increment() override { ++_value; }

	void logValue() override { logger->writeNumber(_value); }

	ICounter* clone() {
		auto* clone = new Counter();

		*clone = *this;

		return clone;
	}

	friend stackixx::Factory;

private:
	[[= stackixx::injected{}]] ILogger* logger;

	size_t _value = 0;
};

class Controller {
public:
	void increment() { counter->increment(); }

	void logCount() { counter->logValue(); }

	friend stackixx::Factory;

private:
	[[= stackixx::injected{}]] ICounter* counter;
};

int main() {
	stackixx::Factory factory;

	factory.addSingleton<ILogger, Logger>();
	factory.addScoped<ICounter, Counter>();

	auto* controllerA = factory.create<Controller>();
	auto* controllerB = factory.create<Controller>();

	controllerA->logCount();
	controllerA->increment();
	controllerA->logCount();
	controllerB->logCount();

	return 0;
}
