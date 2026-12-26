#pragma once

#include <algorithm>
#include "../framework.h"

// Produces a new vector containing the transformed elements.
template<>
struct Functor<std::vector>
{
    template<typename A, typename B, typename Alloc>
    static auto fmap(
        const Function<A, B>& f,
        const std::vector<A, Alloc>& xs
    )
        -> std::vector<B>
    {
        std::vector<B> result;

        // Apply the function f to each element of xs
        // and append the resulting values to result.
        std::transform(
            xs.begin(), xs.end(),
            std::back_inserter(result),
            f
        );
        return result;
    }
};

// Applies a collection of functions
// to a collection of values.
template<>
struct Applicative<std::vector> : Functor<std::vector>
{
    template<typename A>
    static std::vector<A> pure(A value)
    {
        // Wrap a single value inside a vector.
        return { std::move(value) };
    }

    template<typename A, typename B>
    static std::vector<B> apply(
        const std::vector<Function<A, B>>& fs,
        const std::vector<A>& xs
    )
    {
        std::vector<B> result;

        // Apply every function in fs to every element in xs.
        for (const auto& f : fs)
            for (const auto& x : xs)
                result.push_back(f(x));

        return result;
    }
};

// Chains computations that produce vectors
// and combines their results into a single vector.
template<>
struct Monad<std::vector> : Applicative<std::vector>
{
    template<typename A, typename B>
    static std::vector<B> bind(
        const std::vector<A>& xs,
        const Function<A, std::vector<B>>& f
    )
    {
        std::vector<B> result;

        // Apply f to each element of the input vector xs.
        for (const auto& x : xs)
        {
            // Each invocation returns another vector.
            auto ys = f(x);

            // Append all elements of the returned vector
            // to result, flattening the nested vectors.
            result.insert(
                result.end(),
                ys.begin(),
                ys.end()
            );
        }

        return result;
    }
};