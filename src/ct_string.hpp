namespace Tools
{

    
    template<Size_T N>
    class ct_string
    {
        // Taken from https://stackoverflow.com/a/77803192/8248900
        
        static_assert( N > Size_T{0} );
        
        static constexpr Size_T n = N - Size_T{1};
        
    private:
        
        char bytes[N];
        
    public:
        
        consteval ct_string()
        {
            for( Size_T i = 0; i < N; ++i )
            {
                bytes[i] = '\0';
            }
        }
//        
        consteval ct_string( const ct_string & rhs )
        {
            for( Size_T i = Size_T{0}; i < N; ++i )
            {
                bytes[i] = rhs[i];
            }
        }
        
        // Construct from a "string literal":
        consteval ct_string( const char(&arr)[N] )
        {
            for( Size_T i = 0; i < N; ++i ) { bytes[i] = arr[i]; }
        }
        
        /*!@brief Return the number of character before the first `'\0'`.
         */
        constexpr Size_T strlen() const
        {
            for( Size_T r = 0; r < n; ++r )
            {
                if( bytes[r] == '\0' ) { return r; }
            }
            return n;
        }
        
        /*!@brief Return the number of characterd before the first '\0'.
         */
        constexpr Size_T size() const
        {
            return strlen();
        }
        
        /*!@brief Return actual size in bytes, including the last '\0' byte.*/
        static constexpr Size_T byte_count() { return N; }
        
        template<IntQ Int>
        constexpr char & operator[](const Int i)
        {
            return bytes[i];
        }
        
        template<IntQ Int>
        constexpr char const & operator[](const Int i) const
        {
            return bytes[i];
        }
        
        constexpr char const * data() const
        {
            return bytes;
        }
    
        /*!@brief Return pointer to the first character.*/
        constexpr char * begin()
        {
            return bytes;
        }
    
        /*!@brief Return pointer to the first character.*/
        constexpr char const * begin() const
        {
            return bytes;
        }
    
        /*@brief Return pointer to the first `\0` character or to the last character if no `\0` appears.*/
        constexpr char * end()
        {
            return bytes + strlen();
        }

        /*@brief Return pointer to the first `\0` character or to the last character if no `\0` appears.*/
        constexpr char const * end() const
        {
            return bytes + strlen();
        }
        
        constexpr std::string_view view() const
        {
            return std::string_view(data(),strlen());
        }
        
        constexpr operator std::string_view () const
        {
            return std::string_view(data(),strlen());
        }
        
        friend std::ostream & operator<<( std::ostream & stream, const ct_string & s )
        {
            return (stream << s.view());
        }
        
        
        operator std::string () const
        {
            return std::string(data(),strlen());
        }
        
        friend std::string ToString( const ct_string & s )
        {
            return std::string(s.data(),s.strlen());
        }
        
  
//        friend constexpr Size_T CharCount( ct_string s )
//        {
//            (void)s;
//            return N - Size_T{1};
//        }
        
        friend constexpr Size_T CharCount( const ct_string & s )
        {
            (void)s;
            return N-Size_T{1};
        }

//        friend constexpr Size_T CharCount( ct_string & s )
//        {
//            (void)s;
//            return N-Size_T{1};
//        }
//        
//        friend constexpr Size_T CharCount( ct_string && s )
//        {
//            (void)s;
//            return N-1;
//        }
        
//
//        operator std::string () const
//        {
//            return std::string(&bytes[0],n);
//        }
//        
//        constexpr operator char const*() const
//        {
//            return data();
//        }
        
//        constexpr const char * c_str() const
//        {
//            char b [N];
//            for( Size_T i = 0; i < N; ++i ) { b[i] = bytes[i]; }
//            return b;
//        }
    };
    
    
    template<Size_T M, Size_T N>
    [[nodiscard]] consteval ct_string<M+N-Size_T{1}> operator+(
        const ct_string<M> & lhs, const ct_string<N> & rhs
    )
    {
        ct_string<M+N-Size_T{1}> result;
        
        // copy up to first nil in lhs:
        for (Size_T i = 0; i < lhs.strlen(); ++i)
        {
            result[i] = lhs[i];
        }
        // copy entire rhs buffer, including trailing nils:
        for (Size_T i = 0; i < rhs.strlen(); ++i)
        {
            result[lhs.strlen()+i] = rhs[i];
        }
//        
//        // zero out the leftovers, if any:
//        for( Size_T i = lhs.strlen() + N; i < M+N-1; ++i )
//        {
//            result[i] = 0;
//        }
        
        return result;
    }
    
    
    template<Size_T M, Size_T N>
    [[nodiscard]] consteval ct_string<M+N-Size_T{1}> operator+(
        const char(&lhs)[M], const ct_string<N> & rhs
    )
    {
        return ct_string<M>(lhs) + rhs;
    }
    
    template<Size_T M, Size_T N>
    [[nodiscard]] consteval ct_string<M+N-Size_T{1}> operator+(
        const ct_string<M> & lhs, const char(&rhs)[N]
    )
    {
        return lhs + ct_string<N>(rhs);
    }
    
    // constexpr string concatenation is a C++20 feature. Older compilers might not support it.
    template<Size_T N>
    [[nodiscard]] constexpr std::string operator+(
        const ct_string<N> & lhs, const std::string & rhs
    )
    {
        return lhs.data() + rhs;
    }
    
    // constexpr string concatenation is a C++20 feature. Older compilers might not support it.
    template<Size_T N>
    [[nodiscard]] constexpr std::string operator+(
        const std::string & lhs, const ct_string<N> & rhs
    )
    {
        return lhs + rhs.data();
    }
    
    template<Size_T t >
    constexpr ct_string<t + 1> ct_tabs = ct_tabs<t-1> + ct_string<2>("\t");
    template<> constexpr ct_string<1> ct_tabs<0> = ct_string<1>("");
    
    template<Size_T t >
    constexpr ct_string<t + 1> ct_spaces = ct_spaces<t-1> + ct_string<2>(" ");
    template<> constexpr ct_string<1> ct_spaces<0> = ct_string<1>("");
    
    
    consteval ct_string<2> to_ct_string( const bool b )
    {
        return b ? "1" : "0";
    }

    // Slows down everything?
    template<IntQ Int>
    consteval ct_string<std::numeric_limits<Int>::digits10+3>
    to_ct_string( const Int i )
    {
        using Int8 = std::int8_t;
        
        constexpr Size_T N = std::numeric_limits<Int>::digits10+3;

        constexpr char digits [11] = "0123456789";

        Int8 x [11];

        ct_string<N> s;

        Size_T x_ptr = 0;

        Int d = static_cast<Int>(((i < Int{0}) ? -i : i) % Int{10});
        Int r = static_cast<Int>(((i < Int{0}) ? -i : i) / Int{10});

        x[x_ptr++] = static_cast<Int8>(d);

        while( r != Int{0} )
        {
            d = static_cast<Int>(r % Int{10});
            r = static_cast<Int>(r / Int{10});

            x[x_ptr++] = static_cast<Int8>(d);
        }

        Int s_ptr = 0;

        if( i < Int{0} )
        {
            s[s_ptr++] = '-';
        }

        // Reverse
        while( x_ptr > Size_T{0} )
        {
            s[s_ptr++] = digits[x[--x_ptr]];
        }

        return s;
    }
} // namespace Tools
