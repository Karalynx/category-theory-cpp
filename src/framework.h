#pragma once

#include <functional>

template<typename A>
using Identity = std::function<A(A)>;

template<typename A>
auto ident() -> Identity<A>
{
    return [](A x) { return x; };
}

template<typename A, typename B>
using Function = std::function<B(A)>;

template<typename A, typename B, typename C>
auto compose(const Function<B, C>& g, const Function<A, B>& f) -> Function<A, C>
{
    return [g, f](A x) {
        return g(f(x));
    };
}


template<template<typename, typename...> class F>
struct Functor
{
    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto fmap(const Function<A, B>& f, const F<A, Args...>& x) -> F<B, Args...>;
};


template<template<typename, typename...> class F>
struct Applicative : Functor<F>
{
    template<
        typename A,
        typename... Args
    >
    static auto pure(const A& x) -> F<A, Args...>;

    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto apply(const F<Function<A, B>, Args...>& ff, const F<A, Args...>& fa) -> F<B, Args...>;
};


template<template<typename, typename...> class F>
struct Monad : Applicative<F>
{
    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto bind(const F<A, Args...>& ma, Function<A, F<B, Args...>>& f) -> F<B, Args...>;

    template<
        typename A,
        typename... Args
    >
    static auto join(const F<F<A, Args...>, Args...>& mma) -> F<A, Args...>
    {
        return bind<A, A, Args...>(
            mma,
            [](const F<A, Args...>& x) { return x; }
        );
    }
};