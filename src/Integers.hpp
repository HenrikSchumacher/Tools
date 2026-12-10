namespace Tools
{
    using Int8    = std::int8_t;
    using Int16   = std::int16_t;
    using Int32   = std::int32_t;
    using Int64   = std::int64_t;
    
    using UInt8   = std::uint8_t;
    using UInt16  = std::uint16_t;
    using UInt32  = std::uint32_t;
    using UInt64  = std::uint64_t;
    
    using FastInt8  = std::int_fast8_t;
    using FastInt16 = std::int_fast16_t;
    using FastInt32 = std::int_fast32_t;
    using FastInt64 = std::int_fast64_t;
    
    using FastUInt8  = std::uint_fast8_t;
    using FastUInt16 = std::uint_fast16_t;
    using FastUInt32 = std::uint_fast32_t;
    using FastUInt64 = std::uint_fast64_t;
    
    namespace Scalar
    {
        template<typename T> constexpr bool ComplexQ = false;
        template<typename T> constexpr bool RealQ    = false;
        
        
        template<typename T, typename Enable = void>
        struct IntegralTypeTraits
        {
            static constexpr bool realQ     = false;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("UnknownType");
            static constexpr auto full_name = ct_string("UnknownType");
        };

        template<> struct IntegralTypeTraits<bool>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("Bool");
            static constexpr auto full_name = ct_string("bool");
        };

        template<> struct IntegralTypeTraits<Int8>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("I8");
            static constexpr auto full_name = ct_string("std::int8_t");
        };
        
        template<> struct IntegralTypeTraits<Int16>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("I16");
            static constexpr auto full_name = ct_string("std::int16_t");
        };
        
        template<> struct IntegralTypeTraits<Int32>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("I32");
            static constexpr auto full_name = ct_string("std::int32_t");
        };
        
        template<> struct IntegralTypeTraits<Int64>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("I64");
            static constexpr auto full_name = ct_string("std::int64_t");
        };
        
#ifdef TOOLS_INT128_AVAILABLE
        template<> struct IntegralTypeTraits<Int128>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("I128");
            static constexpr auto full_name = ct_string("signed __int128_t");
        };
#endif // TOOLS_INT128_AVAILABLE
        
        template<> struct IntegralTypeTraits<UInt8>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("U8");
            static constexpr auto full_name = ct_string("std::uint8_t");
        };
        
        template<> struct IntegralTypeTraits<UInt16>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("U16");
            static constexpr auto full_name = ct_string("std::uint16_t");
        };
        
        template<> struct IntegralTypeTraits<UInt32>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("U32");
            static constexpr auto full_name = ct_string("std::uint32_t");
        };
        
        template<> struct IntegralTypeTraits<UInt64>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("U64");
            static constexpr auto full_name = ct_string("std::uint64_t");
        };
        
#ifdef TOOLS_INT128_AVAILABLE
        template<> struct IntegralTypeTraits<UInt128>
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("U128");
            static constexpr auto full_name = ct_string("unsigned __int128_t");
        };
#endif // TOOLS_INT128_AVAILABLE
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,Size_T>
                &&
                !std::is_same_v<T,Int64>
                &&
                !std::is_same_v<T,Int32>
                &&
                !std::is_same_v<T,Int16>
#ifdef TOOLS_INT128_AVAILABLE
                &&
                !std::is_same_v<T,Int128>
#endif // TOOLS_INT128_AVAILABLE
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("Size_T");
            static constexpr auto full_name = ct_string("std::size_t");
        };

        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,char>
                &&
                !std::is_same_v<T,Int8>
                &&
                !std::is_same_v<T,UInt8>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("char");
            static constexpr auto full_name = ct_string("char");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,signed char>
                &&
                !std::is_same_v<T,Int8>
                &&
                !std::is_same_v<T,char>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("signed char");
            static constexpr auto full_name = ct_string("signed char");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,unsigned char>
                &&
                !std::is_same_v<T,UInt8>
                &&
                !std::is_same_v<T,char>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("unsigned char");
            static constexpr auto full_name = ct_string("unsigned char");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,int>                
                &&
                !std::is_same_v<T,Int64> // Should actually be forbidden.
                &&
                !std::is_same_v<T,Int32>
                &&
                !std::is_same_v<T,Int16>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("int");
            static constexpr auto full_name = ct_string("int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,unsigned int>
                &&
                !std::is_same_v<T,UInt64>
                &&
                !std::is_same_v<T,UInt32>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("unsigned int");
            static constexpr auto full_name = ct_string("unsigned int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,short int>
                &&
                !std::is_same_v<T,Int64> // Should actually be forbidden.
                &&
                !std::is_same_v<T,Int32> // Should actually be forbidden.
                &&
                !std::is_same_v<T,Int16>
                &&
                !std::is_same_v<T,int>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("short int");
            static constexpr auto full_name = ct_string("short int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,unsigned short int>
                &&
                !std::is_same_v<T,UInt64> // Should actually be forbidden.
                &&
                !std::is_same_v<T,UInt32> // Should actually be forbidden.
                &&
                !std::is_same_v<T,UInt16>
                &&
                !std::is_same_v<T,unsigned  int>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("unsigned short int");
            static constexpr auto full_name = ct_string("unsigned short int");
        };
        
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,long int>
                &&
                !std::is_same_v<T,Int64>
                &&
                !std::is_same_v<T,Int32>
                &&
                !std::is_same_v<T,Size_T>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("L");
            static constexpr auto full_name = ct_string("signed long int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,long long int>
                &&
                !std::is_same_v<T,Int64>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("LL");
            static constexpr auto full_name = ct_string("signed long long int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,unsigned long int>
                &&
                !std::is_same_v<T,UInt64>
                &&
                !std::is_same_v<T,UInt32>
                &&
                !std::is_same_v<T,Size_T>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("UL");
            static constexpr auto full_name = ct_string("unsigned long int");
        };
        
        template<typename T>
        struct IntegralTypeTraits<
            T,
            typename std::enable_if_t<
                std::is_same_v<T,unsigned long long int>
                &&
                !std::is_same_v<T,UInt64>
            >
        >
        {
            static constexpr bool realQ     = true;
            static constexpr bool complexQ  = false;
            static constexpr auto type_name = ct_string("ULL");
            static constexpr auto full_name = ct_string("unsigned long long int");
        };
        
        template<typename T> requires std::is_integral_v<T>
        static constexpr bool RealQ<T> = IntegralTypeTraits<T>::realQ;
        
        template<typename T> requires std::is_integral_v<T>
        static constexpr bool ComplexQ<T> = IntegralTypeTraits<T>::complexQ;
        
        
    } // namespace Scalar
    
    
    template<SignedIntQ Int>
    TOOLS_FORCE_INLINE constexpr bool NegativeQ( cref<Int> a )
    {
        return (a < Int{0});
    }
    
    template<UnsignedIntQ Int>
    TOOLS_FORCE_INLINE constexpr bool NegativeQ( cref<Int> a )
    {
        (void)a;
        return false;
    }
    
    template<IntQ Int>
    TOOLS_FORCE_INLINE constexpr bool PositiveQ( cref<Int> a )
    {
        return (a > Int{0});
    }
    
    template<IntQ Int>
    TOOLS_FORCE_INLINE constexpr bool ZeroQ( cref<Int> a )
    {
        return a == Int{0};
    }
}

