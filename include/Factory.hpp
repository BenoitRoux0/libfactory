#ifndef FACTORY_HPP
#define FACTORY_HPP

#include "IClonable.hpp"
#include <meta>
#include <print>
#include <reflutils.hpp>

struct injected {};

class Singleton: public IClonable
{
public:
    IClonable* clone() override
    {
        return this;
    }
};

template <size_t S = 64>
class BasicFactory {
public:
    consteval BasicFactory(): _singletonsCount(0), _scopedsCount(0) { }

    template <typename I, typename T>
    bool  addSingleton() {
        T* t = this->create<T>();

        _singletons[_singletonsCount] = std::make_pair(std::meta::identifier_of(^^I), t);

        ++_singletonsCount;
        return true;
    }

    template <typename I>
    I*   getSingleton() {
        constexpr auto interface_id = std::meta::identifier_of(^^I);
        void* info = nullptr;

        for (auto singleton: _singletons) {
            if (singleton.first == interface_id)
                info = singleton.second;
        }

        return (I*) info;
    }

    template <typename I, typename T>
    bool  addScoped() {
        T* t = this->create<T>();

        _scopeds[_scopedsCount] = std::make_pair(std::meta::identifier_of(^^I), t);

        ++_scopedsCount;
        return true;
    }

    template <typename I>
    I*   getScoped() {
        constexpr auto interface_id = std::meta::identifier_of(^^I);

        void* info = nullptr;

        for (auto scoped: _scopeds) {
            if (scoped.first == interface_id)
                info = scoped.second;
        }

        return (I*) ((I*) info)->clone();
    }

    template <typename T>
    consteval auto getInjected() {
        return reflutils::membersWith<T, [](std::meta::info m) { return reflutils::hasAnnotation<injected>(m); }>();
    }

    template <typename T>
    T*  inject(T* t) {
        constexpr static auto injectedMembers = std::define_static_array(getInjected<T>());

        template for (constexpr auto member: injectedMembers) {
            constexpr auto member_type = std::meta::remove_pointer(std::meta::type_of(member));

            void* instance = getSingleton<typename [:member_type:]>();

            if (instance == nullptr)
                instance = getScoped<typename [:member_type:]>();

            if (instance == nullptr)
                throw new std::exception();

            t->[:member:] = (typename [:member_type:]*) instance;
        }

        return t;
    }

    template <typename T>
    T*   create() {
        T* t = new T();

        return inject(t);
    }

private:
    std::array<std::pair<std::string_view, void*>, S>  _singletons;
    size_t  _singletonsCount;

    std::array<std::pair<std::string_view, IClonable*>, S>  _scopeds;
    size_t  _scopedsCount;

};

typedef BasicFactory<64> Factory;

#endif // FACTORY_HPP
