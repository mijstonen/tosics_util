#pragma once
//info.hpp
#ifndef INFO_HPP_
#  define INFO_HPP_ 1

#  include "util.hpp"

//@{
/**
 * @brief custom formatters that display the symbol or expression allong with the value.
 *
 * Usage INFO(VARVAL(value)); ,.... INFO(PTRCHRNUMHEX(address));
 */
//:VARVAL
/// gives expression list of 2 strings, the first is the variable name the second its natuarally streamed value
#  define VARVAL(_ARG) #_ARG"=",\
    tosics::util::custom_quote(_ARG)

//:VARVALHEX
/// as VARVAL but the value (if nummeric) is presented hexadecimally
#  define VARVALHEX(_ARG)  #_ARG"=",\
    ( tosics::util::AppliedInfoSettingsPtr->next_hex(),tosics::util::custom_quote(_ARG) )

//:VARCHRNUM
/** @brief byte specific VARVAL, represent byte as number not as character

 (u)int8_t types tend to be printed as a character by the default type overloading.
 By casting it to unsigned we select the number printing overload of ostream
 */
#  define VARCHRNUM(_ARG) #_ARG"=",\
    tosics::util::custom_quote(CHAR2UINT_CAST(_ARG))

//:VARCHRNUMHEX
/// Like VARCHRNUM but the byte is hexadecimally formatted
#  define VARCHRNUMHEX(_ARG) #_ARG"=",\
    ( tosics::util::AppliedInfoSettingsPtr->next_hex(2),tosics::util::custom_quote(CHAR2UINT_CAST(_ARG)))


#define DEREF_OBJECT
#ifdef DEREF_OBJECT  // requires operator << for *_ARG
//:PTRVAL
/// gives expression list of 4 strings, the first is the pointer name, the second its std::ostream pointer representation, 3th is -> and the 4th is the pointed value
#  define PTRVAL(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG)),\
    "->",\
    (tosics::util::Is_null(_ARG)? "(nullptr)" \
                     : tosics::util::custom_quote(*_ARG) )

//:PTRVALHEX
/// gives expression list of 4 strings, the first is the pointer name, the second its std::ostream pointer representation, 3th is -> and the 4th is the pointed value as hexadecimal
    #  define PTRVALHEX(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG)),\
    "->",\
    (tosics::util::Is_null(_ARG)? "(nullptr)" \
                     : (tosics::util::AppliedInfoSettingsPtr->next_hex(),tosics::util::custom_quote(*_ARG)) )

//:PTRCHRNUMHEX
/// Combines PTRVAL and VARCHRNUMHEX (pointed character byte value is represented hexadecimal)
#  define PTRCHRNUMHEX(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG)),\
    "->",\
    (tosics::util::Is_null(_ARG)? "(nullptr)" \
                     : ( tosics::util::AppliedInfoSettingsPtr->next_hex(2),tosics::util::custom_quote(CHAR2UINT_CAST(*_ARG))) )

#else // no DEREF_OBJECT
//:PTRVAL
/// gives expression list of 2 strings, the first is the pointer name the second its std::ostream pointer representation
#  define PTRVAL(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG))

//:PTRVALHEX
/// As PTRVAL but the pointed value is represented hexadecimal
#  define PTRVALHEX(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG))

//:PTRCHRNUMHEX
/// Combines PTRVAL and VARCHRNUMHEX (pointed character byte value is represented hexadecimal)
#  define PTRCHRNUMHEX(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG))
#endif

//:PTRADR
/// gives expression list of 2 strings, the first is the pointer name the second its std::ostream pointer representation
#  define PTRADR(_ARG) #_ARG"=",\
    tosics::util::custom_quote(reinterpret_cast<const void*>(_ARG))



//:VARVALS:// i.s.o INFO(VARVAL(a),VARVAL(b),VARVAL(c) you can also write INFO(VARVALS(a,b,c))
#define VARVALS(...) tosics::util::varvals(VSTRINGS(__VA_ARGS__),__VA_ARGS__)

//@}


//@{
/// @brief macros depending on preprocessor definitions DEBUG and ALLOC_DEBUG

//:DBG_INFO
#  if DEBUG
/// DEBUG depended (enabled) better then printf easy to use (with format specifier) printing for the sole purpose of debugging
/// @sa INFO
#    define DBG_INFO(...) INFO(__VA_ARGS__)
#    define DBG_INFO_FUNC INFO_FUNC
#  else
/// DEBUG depended (enabled) better then printf easy to use (with format specifier) printing for the sole purpose of debugging
#    define DBG_INFO(...)
#    define DBG_INFO_FUNC
#  endif

#  if ALLOC_DEBUG
/// ALLOC_DEBUG dependend (enabled) better then printf easy to use (with format specifier) printing for the sole purpose of debugging
/// @sa INFO
#    define ALDBG_INFO(...) INFO(__VA_ARGS__)
#  else
/// ALLOC_DEBUG dependend (enabled) better then printf easy to use (with format specifier) printing for the sole purpose of debugging
#    define ALDBG_INFO(...)
#  endif
//@}

//:INFO
/**
 @brief enabled: Lets you quicky and systematically print variables. Better for debugging then standard printing.
 @param ... expects any amount of objects that can be streamed to std::ostream.
 @sa VARVAL() PTRVAL() VARVALHEX() VARCHRNUM() VARCHRHEXNUM()

 \code INFO( a, b, c) \endcode
 does the same as
 \code std::cout << a << ' ' << b << ' ' << c << ' ' << std::endl \endcode
 but with less typing. It is intended to be used with macro's aka VARVAL,PTRVAL... as a low level and low entry
 debugging aid. Those macro's make labels from the given variable and display the value (as of cout<< object standard
 or self defined operator << ) in single quotes.

 @b examples
 \code
 float my_value = 26.0; int div_num=5;

 // simple INFO example
 // -------------------
 INFO("my value text is",my_value","devided by",divnum,"is",my_value/div_num);

 // output "my value text is 26.000000 divided by 5 is 5.200000\n";

 // INFO with VARVAL example
 // ------------------------
 INFO(VARVAL(my_value),"divided by",VARVAL(div_num),"is",VARVAL(my_value/div_num));
 // produces
 std::cout<<"my_value"<<"="<<' '<<''''<<my_value<<''''<<' '
          <<"divided by"<<' '<<"div_num<<"="<<' '<<''''<<div_num<<''''<<' '
          <<"is"<<' '
          <<"my_value/div_num"<<' '<<''''<<my_value/div_num<<''''<<' '
          <<std::endl;

 // output: "my_value= '26.000000' divided by div_num= '5' is my_value/div_num= '5.200000'\n"


 \endcode

 @remarks INFO delibberately is designed to avoid custom formatting to keep it as simple as possible.
          If really needed you can still do custom formatting for a certain type of object by defining a operator<< .
          Or sometimes fall back to ordinary printing.
          Developers are in a hurry when debugging, they hate typing more then stricktly required, they should choose
          INFO to display variables e.t.c. i.s.o. plain printf or cout<< . The other application is to fabricate
          strings for embedded languages (aka a specific interpreter, html or embedded (dynamic) sql).
*/

//:INFO_FUNC:// Fast easy display function
#define INFO_FUNC INFO(BOOST_CURRENT_FUNCTION)

/** @note None of the util functions below should be used directly!
 * Use the macro's enlisted above (start reading about INFO)
 */

namespace tosics::util {

//:onullstream:// For providing s ostream& that supresses writing (aka /dev/null)
    class
onullstream : public std::ostream
{
    class : public std::streambuf
    {
      public:
        int overflow(int _c) override final
        {
            return _c;
        }

    }   hole;

  public:
    using std::ostream::ostream;

    static onullstream* SinkPtr() {
        static onullstream TheSinkInstance;
        return &TheSinkInstance;
    }


    onullstream()
    : onullstream(&hole)
    {
    }
};

  /// @brief Data or settings to support the INFO system, alling easy change and extension
  class InfoSettings
  {
    public:
      //@{ configurable
      std::ostream* ostreamPtr= &std::cout;
      const char* objectSeparation= " ";
      const char* pairItemsSeparation= ":";
      const char* customQuote= "'";
      const char* containerStart="{";
      const char* containerItemSeparation=",";
      const char* containerEnd="}";
      const char* tupleStart="(";
      const char* tupleItemSeparation=",";
      const char* tupleEnd=")";                         //TODO: see util.cpp:InfoSettings::validateFailed()
      //@} configurable

      // work variables
      short objOnLineCnt= 0;
      short hex_once= false;

      /// @brief Perform some basic checks that ensure that following INFO will perform valid output.
      /// @return 0 if all is OK, >0 OK but unusual, <0 if not OK to be used with STATEREPORT
      state_t validateFailed() const;

      /// @brief for macros to display a hexadecimal value, 0: not hex  >0: hex, value to set with  <0: hex
      void inline next_hex(short _width=-1)
      {
          hex_once= _width;
      }
  };

  extern thread_local InfoSettings *AppliedInfoSettingsPtr;  // implemented in utils.cpp

//@{
/// @brief Basic low level definitions

// Explicitly defining how objects are separated can be used to customize
// formatting and debugging the 'info' module.
    inline char const*
ObjectSeparation()
{
    return AppliedInfoSettingsPtr->objectSeparation;
}
    inline char const*
PairItemsSeparation()
{
    return AppliedInfoSettingsPtr->pairItemsSeparation;
}

    inline char const*
CustomQuote()
{
    return AppliedInfoSettingsPtr->customQuote;
}

    inline char const*
ContainerStart()
{
    return AppliedInfoSettingsPtr->containerStart;
}

    inline char const*
ContainerItemSeparation()
{
    return AppliedInfoSettingsPtr->containerItemSeparation;
}

    inline char const*
ContainerEnd()
{
    return AppliedInfoSettingsPtr->containerEnd;
}


    inline char const*
TupleStart()
{
    return AppliedInfoSettingsPtr->tupleStart;
}
    inline char const*
TupleItemSeparation()
{
    return AppliedInfoSettingsPtr->tupleItemSeparation;
}
    inline char const*
TupleEnd()
{
    return AppliedInfoSettingsPtr->tupleEnd;
}


/*
 To count objects that are printed on the same line. By function encapsulation
 of the object we can have the counter in a header-only implementation. Generally
 global (static) variables are bad. Here it is somewhat improved by use of
 thread local storage. Also in forked processes and mpi based processes independed
 (threat) processes do not effect each other. It would be better to store
 context in a separate object and operate from there. That could be one of the
 future directions of info.
*/
    inline short&
ObjOnLineCntRef()
{
    return AppliedInfoSettingsPtr->objOnLineCnt;
}
    inline std::ostream*&
OstreamPtrRef()
{
    return AppliedInfoSettingsPtr->ostreamPtr;
}
//:INFO_STREAM_PTR
#  define INFO_STREAM_PTR (tosics::util::OstreamPtrRef())

    inline void
Redirect_info_to( std::ostream* target_)
{
    // We can not have *nullptr as ostream reference. Instead we refer to a onullstream object.
    // It is safe to write to it. But the net result is that there is no output.
    INFO_STREAM_PTR= target_ ?target_ :onullstream::SinkPtr();
}
//:INFO_TO
/// @brief redirect INFO to other stream
#  define INFO_TO(TargetOstream_) tosics::util::Redirect_info_to( & TargetOstream_ )


class NextLines
{
  // This type is to let specilized template function do_stream( NextLines)
  // issue a newline. The postfix '_tag' indicates that this class is used only
  // as a type selection mechanism by the compiler.
  // see void do_stream( NextLines)
  public:
    short count=0;

    NextLines(short _count=0)
    : count(_count)
    {}
};
//:ENDL
/// @brief issue newline and flush (aka << std::endl)
#  define ENDL tosics::util::NextLines(1)

//:ENDLINES
/// @brief issue newline and flush (aka << std::endl)
#  define ENDLINES(extra_newlines) tosics::util::NextLines(extra_newlines)

//@}
//______________________________________________________________________________

/*ENABLE IF THERE IS A << OPERATOR FOR Object_T */
    template  <
        typename Object_T,
        std::enable_if_t< is_to_stream_writable<std::ostream, Object_T const&>::value, bool> HasWrOpr= true
    >
    inline void
now_stream_object( std::ostream* os_ ,Object_T const& _object)
{
    ( *os_ )<< _object;
}
/*ELSE*/
    template  <
        typename Object_T,
        std::enable_if_t< not is_to_stream_writable<std::ostream, Object_T const&>::value, bool> HasWrOpr= false
    >
    inline void
now_stream_object( std::ostream* os_ ,Object_T const&)
{
    ( *os_ )<< RED <<"?"<<WHITE;
}
/*END ENABLE IF*/

    template<>
    inline void
now_stream_object<bool>( std::ostream* os_ , bool  const& _object)
{
    now_stream_object( os_, ( _object?"true":"false" ));
}
    template<>
    inline void
now_stream_object<std::nullptr_t>( std::ostream* os_ , std::nullptr_t const&)
{
    // std::nullptr_t is not a pointer so it needs its own specialization
    //FAKE_USE(_object);
    now_stream_object( os_, "nullptr");
}



//@{
/// @brief Specialize for floating point types because they need to presented with the correct precision.
    template  <typename Object_T>
    inline void
now_stream_object_fp( std::ostream* os_ , Object_T const& _object)
{
    (*os_) <<std::setprecision( std::numeric_limits<Object_T>::max_digits10) << _object;
}
    template<>
    inline void
now_stream_object<float>( std::ostream* os_ , float const& _object)
{
  now_stream_object_fp( os_, _object);
}
    template<>
    inline void
now_stream_object<double>( std::ostream* os_ , double const& _object)
{
  now_stream_object_fp( os_, _object);
}
    template<>
    inline void
now_stream_object<long double>( std::ostream* os_ , long double  const& _object)
{
  now_stream_object_fp( os_, _object);
}

//@}
//______________________________________________________________________________
//@{
    template<typename Value_T>
    inline std::string
custom_quote( Value_T const& _value)
{
    // alias to h1
    short& hx1= AppliedInfoSettingsPtr->hex_once;

    // before stream object
    std::ostringstream ss;
    ss << CustomQuote();
    char prior_fill=' ';
    if (hx1) {
        ss<< "0x";
        if ( hx1> 0 ) {
            prior_fill= ss.fill('0');
            ss<< std::setw( hx1);
        }
        ss<< std::hex;
    }

    now_stream_object( &ss, _value);

    // after stream object
    if (hx1) {
        ss<< std::dec;
        ss.fill(prior_fill);
        hx1= 0;
    }
    ss << CustomQuote();
    return /*std::move(*/ ss.str() /*)*/;
}
//@}
//______________________________________________________________________________

// Only the do_stream() template function accesses the stream object (in this
// case std::cout). This has the advantage that the device may change to
// std::cerr, std::clog, a file e.g. without need to modify the actual use of
// the INFO macro's.
    template <typename Object_T>
    inline void
do_stream( Object_T const& _object)
{
    if ( ObjOnLineCntRef() >= 1 ) {
        ( *(OstreamPtrRef()) )<< ObjectSeparation();
    }
    ++(ObjOnLineCntRef());
    now_stream_object<Object_T>( OstreamPtrRef(), _object);
}
    template <>
    inline
void do_stream( NextLines const& _nextlines)
{
    ObjOnLineCntRef()=0;

    for( auto nextlines= _nextlines.count; nextlines> 0; --nextlines ) {
        (*OstreamPtrRef())<<'\n';              // does (possibly) not flush buffer
    }//for
}
    inline void
info()
{
    ObjOnLineCntRef()=0;
    ( *(OstreamPtrRef()) )<< std::endl;    // flushes buffer
}
    template<typename Last_T>
    inline void
info( Last_T const& _last)
{
    do_stream( _last);
    info();
}
    template<typename First_T, typename... Remaining_T>
    inline void
info( First_T const& _first, Remaining_T const&... _remaining)
{
    do_stream( _first);
    info( _remaining...);
}
#define INFO(...) tosics::util::info(__VA_ARGS__)

    template <typename NextValue_T>
    void
argValues2StrVector( std::vector<std::string>* values_, NextValue_T const& _next_value_t )
{
    values_->push_back(custom_quote(_next_value_t));
}
//@{ VARVALS macro assistance
    template<typename FirstValue_T, typename... RemainingValues_T>
    void
argValues2StrVector( std::vector<std::string>* values_,
                          FirstValue_T const& _first_value, RemainingValues_T const&...  _remaining_values)
{
    argValues2StrVector( values_,_first_value);
    argValues2StrVector( values_,_remaining_values...);
}
    state_t
zipLeftsAndRightsJoin2Str( std::string *out_
                         , std::vector<std::string> const& _lefts
                         , char const* _left_right_separator
                         , std::vector<std::string> const& _rights
                         , char const* _zippedSeparator
                         );
void __varvals_merge_with_lables(std::string* out_, char const * _args_str, std::vector<std::string> const& _values);

    template <typename... VA_ARGS_T>
    std::string
varvals(char const * _args_str, VA_ARGS_T const&... _va_args)
{
    // extract values
    std::vector<std::string> values;
    argValues2StrVector( &values,  _va_args...);

    std::string return_value;
    __varvals_merge_with_lables( &return_value, _args_str, values);

    return return_value;
}
//@} VARVALS macro assistance



//@{ NEW DEVELOPMENT  genereric operator << to pretty printing (small) containers for all sequence containers
// (concept) requirements(CONTAINER_T _c) _c.begin(); _c.end(); CONTAINER_T::const_iterator::operator++()
//           NOTE: cbegin() and cend() would not work for
//          IMPORTAND: Use with any other type of containers (aka associative...) is undefined.
//


// Do NOT call the following function directly, only to be used from STREAM2STR,
// which creates a in place anominous ostringstream instance, hence it will not fail at runtime.
    inline std::string
$$$STREAM2STR_convert(const std::ostream& _ostringstreamWithMsgsOutputOperatorStream)
{
    auto stringstreamPtr= dynamic_cast<const std::ostringstream*>(&_ostringstreamWithMsgsOutputOperatorStream);

    if ( stringstreamPtr ) {
        // dynamic cast succeeded, ostrostringstream method calls) are possible
        return stringstreamPtr->str();
    }
    // otherwise (unlikely), show present static warning message
    // wrap this inline function in the STREAM2STR macro to guearantee, this will never happen.
    return "SEVERE WARNING: tosics::util::STREAM2STR_convert(_ostringstreamWithMsgsOutputOperatorStream) could not return intended message due to failing dynamic_cast!";
}

//:STREAM2STR
// Stream messages directly to a string, the responibility of allocating memory space for tyhe dynamic sized message is enirely deligated to ostringstream.
// example:
//   std::string ErrorMsg;  // Outer (global) scope declared.
//   ....later....  in a deeper scope.
//   ErrorMsg= STREAM2STR("Unable to set environment variable "<< ENV_CPX_VALIDATION_HASH);
//   // use the created message string
//   throw std::runtime_error(ErrorMsg);
//
#define STREAM2STR(_MSGS) tosics::util::$$$STREAM2STR_convert((std::ostringstream()<<_MSGS))

//:FUNC_MSG
// Similar to STREAM2STR but prefixes the message with source file and function/method location information
#define FUNC_MSG(_MSGS)  STREAM2STR("File:"<<__FILE__<<" function:"<<BOOST_CURRENT_FUNCTION <<" line:"<<__LINE__<<": "<<_MSGS)


//TODO: move to other include file that depends on info.hpp
    template<
        class _TargetT,
        class _OriginT,
        class _ExceptionT
        // class... 0<= remaining arguments for exception
    >
    _TargetT
$$$Dynamic_cast_orThrowException(_OriginT _origin, std::string _exceptionMessage /*,..*/ )
{
    _TargetT target= dynamic_cast<_TargetT>(_origin);
    if (target) {
        [[likely]]
        return target;
    }
    // otherwise
    std::string message= STREAM2STR("dynamic cast to "<< tosics::util::type_name<_TargetT>()<<' '<< \
     _exceptionMessage<<" . origin of type: "<<tosics::util::type_name<decltype(_origin)>( ));
    ThrowBreak(_ExceptionT(message));
}

// Provide as much as possible information at the source location
#define DYNAMIC_CAST_OR_THROWEXCEPTION(_TargetT,_origin,_ExceptionT,_message /*,...*/) \
    tosics::util::$$$Dynamic_cast_orThrowException<_TargetT,decltype(_origin),_ExceptionT> \
            (_origin,FUNC_MSG(_message << " . orgin: "<<#_origin<<"  ")/*,...*/)



//
// gcc 128 bit integer representation, fixed size (ffffffffffffffff:ffffffffffffffff) presesentation, as upper and lower 64 bit pair
//
// usage:
//   uint128_t my_128bitValue{0xFFF0FFF0FFF0FFF0FFF0FFF0FFF0FFF0uLL};
//   INFO(VARVAL(my_128bitValue));
//
//    ... ;

inline std::string hex128str(uint128_t const& _128bitValue) {
    std::ostringstream stream_which_returns_string;
    uint64_t upper64bit=  _128bitValue>> 64;
    uint64_t lower64bit=  uint64_t(_128bitValue);
    stream_which_returns_string
        << std::setw(16)<< std::setfill('0')<< std::hex<< upper64bit <<':'
        << std::setw(16)<< std::setfill('0')<< std::hex<< lower64bit
        ;
    return stream_which_returns_string.str();
}

    class
StringFrom128bitUInt // Simple class to manage the string memeory needed for the 128 bit representation
: public std::string
{
  public:
    StringFrom128bitUInt(uint128_t const& _u)
    : std::string(hex128str(_u))
    {
    }

    StringFrom128bitUInt(int128_t const& _u)
    : StringFrom128bitUInt(static_cast<uint128_t const&>(_u))
    {
    }
    StringFrom128bitUInt()
    : StringFrom128bitUInt(uint128_t(0))
    {
    }
};

    inline std::ostream&
operator << ( std::ostream& os_, const uint128_t& _u128 )
{
    // Outputs the std::string part of the temorary StringFrom128bitUInt object
    os_<< StringFrom128bitUInt(_u128);
    return os_;
}


// Allows representing pairs and thereby also maps can be represented (as containers of pairs).
    template
    <   std_ostream OS_T
    ,   typename T1
    ,   typename T2
    >
OS_T& operator << (OS_T& os_, const std::pair<T1,T2>& _pair)
{
    return os_ << _pair.first<< PairItemsSeparation() <<_pair.second;
}

//:for_each_alternate
//like for_each, but "alternates" the action with another action only and always between the foreach action
//This is a very common case where the alternation is a separation between the other action (aka:
//comma separated values).
//modified algorithm, body origin: /usr/include/c++/6/bits/stl_algo.h:for_each()
    template
    <   typename _InputIterator
    ,   typename _Function
    ,   typename _AlternateFn
    >
    _Function
for_each_alternate(_InputIterator __first, _InputIterator __last, _Function __f, _AlternateFn __af)
{
    // concept requirements
    __glibcxx_function_requires(_InputIteratorConcept<_InputIterator>)
    __glibcxx_requires_valid_range(__first, __last);


    if ( __first!=__last ) {
    for(;;) {
        __f(*__first);
        ++__first;
        if ( __first == __last ) {
            break;
        }
        //else: alternate actions between actions of __f
        __af(*__first);
    }
    }

    return _GLIBCXX_MOVE(__f);
}

namespace // anonymous
{ // anonymous namespace to only use what is defined here in this module / this file

// Implementation body. Some containers require a different template signature.
    template
    <   std_ostream OS_T
    ,   typename ITERATOR_T
    >
    OS_T&
_operator_shiftleft_body(OS_T& os_,  ITERATOR_T const& _begin, ITERATOR_T const& _end)
{
    os_<< ContainerStart();
    for_each_alternate( _begin, _end,
        [&os_]/*print item*/(auto const& _item) {
            os_ << _item;
        },
        [&os_]/*alternate with printing item separation*/(auto const&) {
            os_ << ContainerItemSeparation();
        }
    );
    os_<< ContainerEnd();
    return os_;
}

    template
    <   std_ostream OS_T
    ,   typename CONTAINER_T
    >
    OS_T&
_operator_shiftleft_body(OS_T& os_,  CONTAINER_T const& _container )
{
    return _operator_shiftleft_body(os_ , _container.begin(), _container.end());
}

    template
    <   std_ostream OS_T
    ,   typename TU_T
    ,   size_t... I
    >
    void
_print_tuple(OS_T& os_, TU_T const& _tup, std::index_sequence<I...>) // requires C++17 index_sequence and folding
{
    os_ << TupleStart();
    (..., (os_ << (I == 0? "" : TupleItemSeparation()) << std::get<I>(_tup)  ));
    os_ << TupleEnd();
}
}// namespace // anonymous

//_____________________________________________________________________________

    template
    <   std_ostream OS_T
    ,       template           // nested template
            <   typename...
            >   typename
        Container_T
    ,   typename... T
    ,   typename std::enable_if_t
        <is_iterable_v<Container_T<T...>>
        , int
        >
    >
    OS_T&
operator << ( OS_T& os_, Container_T<T...> const& _container )
{
    return _operator_shiftleft_body(os_,_container);
}


//_____________________________________________________________________________
    template
    <   typename OS_T
    ,   typename T
    ,   std::size_t N
    >
    OS_T&
operator << (OS_T& os_,  std::array<T,N>const& _container   /* TODO: enable if it is a bounded std::array*/)
{
    return _operator_shiftleft_body( os_ , _container);
}

/*
 operate with normal arrays, however char[] is considered the representation for C terminated C strings.
 We have to exclude char[] arrays. It becomes more complex when 16 bit or 32 bit character codes are used.
 We do not need this, we could use std::array which is is almost the same and has some advantages.
 But the real challange is to get the signature for a native array right. That is the
 " T const (&_container)[N]" part.
 With upcomming binary streaming operators ( using < and > ), it is no issue.

        Use string.c_str() to as argument. Resolve by exluding string.
 */


    template
    <   typename OS_T
    ,   typename T
    ,   std::size_t N
    ,   typename std::enable_if_t
        <  !   std::is_same_v<T, char>
        &&  std::is_array_v<T[N]>
        , int
        >
    >
    OS_T&
operator << (OS_T& os_, T const (&_container)[N] )
{
    return _operator_shiftleft_body( os_ , std::begin(_container), std::end(_container));
}

    template
    <   typename OS_T
    ,   typename ... T
    >
    OS_T&
operator << (OS_T& os_, std::tuple<T...> const& _tup)
{
    _print_tuple( os_, _tup, std::index_sequence_for<T...>{});
    return os_ ;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////


//@} NEW DEVELOPMENT
}// namespace tosics::util
//@}



#endif // INFO_HPP_ 1


