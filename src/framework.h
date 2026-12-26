#pragma once

#include <functional>

// Identity type constructor.
template<typename A>
using Identity = std::function<A(A)>;

// Identity function.
//
// Returns a function that returns its input.
template<typename A>
auto ident() -> Identity<A>
{
    return [](A x) { return x; };
}

// Represents a function that transforms a
// value of type A into a value of type B.
template<typename A, typename B>
using Function = std::function<B(A)>;


// Combines two functions into a single function.
//
// The resulting function first applies f and then applies g.
template<typename A, typename B, typename C>
auto compose(const Function<B, C>& g, const Function<A, B>& f) -> Function<A, C>
{
    return [g, f](A x) {
        return g(f(x));
    };
}

// Functor type class.
template<template<typename, typename...> class F>
struct Functor
{
    // Applies a function to the contained value while
    // preserving the functor's structure.
    //
    // A - Original value type.
    // B - Transformed value type.
    // f - Function transforming A into B.
    // x - Functor containing a value of type A.
    //
    // Returns a Functor containing a value of type B.
    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto fmap(const Function<A, B>& f, const F<A, Args...>& x) -> F<B, Args...>;
};


// Applicative type class.
template<template<typename, typename...> class F>
struct Applicative : Functor<F> // Inherits operations from Functor
{
    // Lifts a value into an applicative context.
    //
    // A - Type of the value to wrap.
    // x - Value of type A to lift into the applicative context.
    //
    // Returns the value wrapped in the applicative context.
    template<
        typename A,
        typename... Args
    >
    static auto pure(const A& x) -> F<A, Args...>;

    // Applies a wrapped function to a wrapped value.
    //
    // The function and its argument are both contained
    // within the same applicative context.
    //
    // A - Type of the function argument.
    // B - Type of the function result.
    // ff - Applicative containing a function from A to B.
    // fa - Applicative containing a value of type A.
    //
    // Returns an applicative containing a value of type B.
    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto apply(const F<Function<A, B>, Args...>& ff, const F<A, Args...>& fa) -> F<B, Args...>;
};


// Monad type class.
template<template<typename, typename...> class F>
struct Monad : Applicative<F> // Inherits operations from Applicative
{
    // Chains a computation over a monadic value.
    //
    // Applies a function to the contained value and combines
    // the resulting monadic computation with the original context.
    //
    // A - Type of the original value.
    // B - Type of the resulting value.
    // ma - Monad containing a value of type A.
    // f - Function transforming A into a monadic value of type B.
    //
    // Returns a monad containing a value of type B.
    template<
        typename A,
        typename B,
        typename... Args
    >
    static auto bind(const F<A, Args...>& ma, Function<A, F<B, Args...>>& f) -> F<B, Args...>;

    // Flattens a nested monadic context.
    //
    // Converts a monad containing another monad into
    // a single monadic context.
    //
    // A - Type of the innermost contained value.
    // mma - Monad containing another monad.
    //
    // Returns a flattened monad containing a value of type A.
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