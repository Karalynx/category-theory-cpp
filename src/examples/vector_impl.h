#pragma once

#include <algorithm>
#include "../framework.h"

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
        std::transform(
            xs.begin(), xs.end(),
            std::back_inserter(result),
            f
        );
        return result;
    }
};

template<>
struct Applicative<std::vector> : Functor<std::vector>
{
    template<typename A>
    static std::vector<A> pure(A value)
    {
        return { std::move(value) };
    }

    template<typename A, typename B>
    static std::vector<B> apply(
        const std::vector<Function<A, B>>& fs,
        const std::vector<A>& xs
    )
    {
        std::vector<B> result;

        for (const auto& f : fs)
            for (const auto& x : xs)
                result.push_back(f(x));

        return result;
    }
};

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

        for (const auto& x : xs)
        {
            auto ys = f(x);

            result.insert(
                result.end(),
                ys.begin(),
                ys.end()
            );
        }

        return result;
    }
};