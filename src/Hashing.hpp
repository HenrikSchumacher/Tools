#pragma once

namespace Tools
{
    template<typename T> struct Hash
    {
        inline Size_T operator()( cref<T> x ) const
        {
            return std::hash<T>()(x);
        }
    };

    template<std::integral T>
    struct Hash<T>
    {
        using is_avalanching = std::true_type; // instruct Boost.Unordered to not use post-mixing
        
        inline Size_T operator()( cref<T> x_0 ) const
        {
            Size_T x = static_cast<Size_T>(x_0);
            x = (x ^ (x >> 30)) * Size_T(0xbf58476d1ce4e5b9);
            x = (x ^ (x >> 27)) * Size_T(0x94d049bb133111eb);
            x =  x ^ (x >> 31);
            return static_cast<Size_T>(x);
        }
    };
    
//    // TODO: We need a better hash for strings.
//    template<> struct Hash<std::string_view>
//    {
//        inline Size_T operator()( std::string_view s ) const
//        {
//            return std::hash<std::string_view>()(s);
//        }
//    };


//    // TODO: We need a better hash for strings.
//    template<> struct Hash<std::string>
//    {
//        inline Size_T operator()( cref<std::string> s ) const
//        {
//            return std::hash<std::string>()(s);
//        }
//    };
    
    
    // https://stackoverflow.com/a/9729747/8248900
    
    template <class T, typename Hash_T = Hash<T>>
    inline void HashCombine(Size_T & seed, const T & x)
    {
        Hash_T hasher;
        seed ^= hasher(x) + Size_T(0x9e3779b9) + (seed << 6) + (seed >> 2);
    }
    
    template<typename S, typename T>
    struct Hash<std::pair<S,T>>
    {
        using is_avalanching [[maybe_unused]] = std::true_type; // instruct Boost.Unordered to not use post-mixing
        
        inline Size_T operator()(const std::pair<S,T> & p) const
        {
            Size_T seed = 0;
            HashCombine(seed, p.first);
            HashCombine(seed, p.second);
            return seed;
        }
    };
    
    
    template<typename T, Size_T n>
    struct Hash<std::array<T,n>>
    {
        using is_avalanching [[maybe_unused]] = std::true_type; // instruct Boost.Unordered to not use post-mixing
        
        inline Size_T operator()(const std::array<T,n> & a) const
        {
            Size_T seed = 0;
            // TODO: This is a good base, but it is inefficient, if T is a small integer type, e.g., UInt8.
            for( Size_T i = 0; i < n; ++i )
            {
                HashCombine(seed, a[i]);
            }
            return seed;
        }
    };

#ifdef TOOLS_INT128_AVAILABLE
    template<> struct Hash<UInt128>
    {
        using is_avalanching = std::true_type; // instruct Boost.Unordered to not use post-mixing
        
        inline Size_T operator()( cref<UInt128> x_0 ) const
        {
            Size_T seed = 0;
            HashCombine(seed, static_cast<Size_T>(x_0));
            HashCombine(seed, static_cast<Size_T>(x_0 >> 64));
            return seed;
        }
    };
    
    template<> struct Hash<Int128>
    {
        using is_avalanching = std::true_type; // instruct Boost.Unordered to not use post-mixing
        
        inline Size_T operator()( cref<Int128> x_0 ) const
        {
            Size_T seed = 0;
            HashCombine(seed, static_cast<Size_T>(x_0));
            HashCombine(seed, static_cast<Size_T>(x_0 >> 64));
            return seed;
        }
    };
#endif // TOOLS_INT128_AVAILABLE
    
    
//    // Obsolete; kept for backward compatibility.
//    template<typename S, typename T>
//    struct pair_hash
//    {
//        using is_avalanching [[maybe_unused]] = std::true_type; // instruct Boost.Unordered to not use post-mixing
//        
//        inline Size_T operator()(const std::pair<S,T> & p) const
//        {
//            Size_T seed = 0;
//            HashCombine(seed, p.first);
//            HashCombine(seed, p.second);
//            return seed;
//        }
//    };
    

//    // Obsolete; kept for backward compatibility.
//    struct array_hash
//    {
//        using is_avalanching [[maybe_unused]] = std::true_type; // instruct Boost.Unordered to not use post-mixing
//        
//        template<typename T, Size_T n>
//        inline Size_T operator()(const std::array<T,n> & a) const
//        {
//            Size_T seed = 0;
//            for( Size_T i = 0; i < n; ++i )
//            {
//                HashCombine(seed, a[i]);
//            }
//            return seed;
//        }
//    };

    
} // namespace Tools
