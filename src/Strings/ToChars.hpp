#pragma once

namespace Tools
{    
    struct ToCharResult
    {
        char * ptr = nullptr;
        bool failedQ = false;
    };
    
    template<typename T>
    struct ToChars
    {
        static constexpr bool implementedQ = false;
    };

    template<typename T>
    struct ToChars<T&> : public ToChars<T>{};
        
    template<IntQ T>
    struct ToChars<T>
    {
        static constexpr bool implementedQ = true;
        
        // digits10 is the number of actual decimal digits _rounded down_.
        static constexpr Size_T char_count = std::numeric_limits<T>::digits10 + Size_T(1) +  std::is_signed_v<T>;

        ToCharResult operator()( char * begin, char * end, const T & x ) const
        {
            auto r = std::to_chars( begin, end, x, 10 );
            return ToCharResult{ .ptr = r.ptr, .failedQ = (r.ec == std::errc::value_too_large)};
        }
    };
    
    template<std::floating_point T>
    struct ToChars<T>
    {
        static constexpr bool implementedQ = true;
        
        static constexpr Size_T char_count = std::numeric_limits<T>::max_digits10 + Size_T(7);
        
        ToCharResult operator()( char * begin, char * end, const T & x ) const
        {
            auto r = std::to_chars( begin, end, x, std::chars_format::general, std::numeric_limits<T>::max_digits10 );
            return ToCharResult{ .ptr = r.ptr, .failedQ = (r.ec == std::errc::value_too_large)};
        }
    };
    
    template<> struct ToChars<bool>
    {
        static constexpr bool implementedQ = true;
        
        static constexpr Size_T char_count = 1;

        ToCharResult operator()( char * begin, char * end, bool x ) const
        {
            if( begin >= end )
            {
                return ToCharResult{ .ptr = begin, .failedQ = true };
            }
            
            *begin = x ? '1' : '0';
            return ToCharResult{ .ptr = begin + 1, .failedQ = false };
        }
    };
    
    template<std::floating_point T>
    struct ToChars<std::complex<T>>
    {
        static constexpr bool implementedQ = true;
        
        static constexpr Size_T char_count = Size_T(2) * ToChars<T>::char_count + Size_T(2);
        
        ToCharResult operator()( char * begin, char * end, const std::complex<T> & x ) const
        {
            if( begin + char_count > end )
            {
                return {.ptr = begin, .failedQ = true};
            }

            auto r = std::to_chars( begin, end, std::real(x), std::chars_format::general, std::numeric_limits<T>::max_digits10 );
            char * ptr = r.ptr;
            *ptr = '+';
            ++ptr;
            r = std::to_chars( ptr, end, std::imag(x), std::chars_format::general, std::numeric_limits<T>::max_digits10 );
            ptr = r.ptr;
            *ptr = 'I';
            ++ptr;
            return {.ptr = ptr, .failedQ = false};
        }
    };
    
    template<EnumClassQ X>
    struct ToChars<X>
    {
        using U = std::underlying_type_t<X>;
        static_assert(IntQ<U>, "");
        
        static constexpr bool implementedQ = true;
        
        // digits10 is the number of actual decimal digits _rounded down_.
        static constexpr Size_T char_count = std::numeric_limits<U>::digits10 + Size_T(1) + std::is_signed_v<U>;

        ToCharResult operator()( char * begin, char * end, const X & x ) const
        {
            auto r = std::to_chars( begin, end, ToUnderlying(x), 10 );
            return ToCharResult{ .ptr = r.ptr, .failedQ = (r.ec == std::errc::value_too_large)};
        }
    };

} // namespace Tools
