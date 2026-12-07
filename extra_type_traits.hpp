#pragma once
//type_traits.hpp
#ifndef TYPE_TRAITS_
#  define TYPE_TRAITS_ 1

// See also: showtraits.cpp test

namespace tosics::util
{

//:is_iterable
// Meta type predicate that result to
// true when T has methods
// * begin()
// * end()
// otherwise
//   false.
// We need this as a minimum requirement for CONTAINER_T, otherwise compilation is as intended to fail.

    template
    <   typename
    ,   typename = std::void_t<>
    > struct
is_iterable
    : std::false_type {}
;
    template
    <   typename T
    > struct
is_iterable
    <   T
    ,   std::void_t
        <   decltype(std::declval<T&>().cbegin())
        ,   decltype(std::declval<T&>().cend())
        >
    >
    : std::true_type {}
;
    template
    <   typename T
    >
    inline constexpr bool
is_iterable_v = is_iterable<T>::value
;
//////////
    template
    <   typename OS_T
    >
    struct
is_std_ostream : std::is_base_of< std::ostream, OS_T > {}
;
    template
    <   typename OS_T
    >
    inline constexpr bool
is_std_ostream_v = is_std_ostream< OS_T >::value
;
    template
    <   typename OS_T
    >
    concept
std_ostream = is_std_ostream_v<OS_T>
;

//---------------------------------------------------------------------------------------------------------------------
// BEGIN stream operator FORWARD declarations
// Declare custom stream operators before the SFINAE check so ordinary lookup can find them.
// Lookup in info.hpp: @{ NEW DEVELOPMENT ... @} NEW DEVELOPMENT for there implementations
    using
uint128_t = unsigned __int128      // FORWARD declared from util.hpp: ± 375
;
    inline std::ostream&
operator << ( std::ostream& os_, const uint128_t& _u128 )
;
    template
    <   std_ostream OS_T
    ,       template           // nested template
            <   typename...
            >   typename
        Container_T
    ,   typename... T
    ,   typename std::enable_if_t<is_iterable_v<Container_T<T...>>, int> = 0
    >
    OS_T&
operator << ( OS_T& os_, Container_T<T...> const& _container )
;
    template
    <   typename OS_T
    ,   typename T
    ,   std::size_t N
    >
    OS_T&
operator << (OS_T& os_, std::array<T, N> const& container_)
;
    template
    <   typename OS_T
    ,   typename T
    ,   std::size_t N
    ,   typename std::enable_if_t<
            !std::is_same_v<T, char> && std::is_array_v<T[N]>,
            int
        > = 0
    >
    OS_T&
operator << (OS_T& os_, T const (&container_)[N])
;
    template
    <   std_ostream OS_T
    ,   typename T1
    ,   typename T2
    >
    OS_T&
operator << (OS_T& os_, std::pair<T1, T2> const& pair_)
;
    template
    <   typename OS_T
    ,   typename... T
    >
    OS_T&
operator<<(OS_T& os_, std::tuple<T...> const& tuple_)
;

// END stream operator forward declarations
//---------------------------------------------------------------------------------------------------------------------

// Container suited for Append_splitted()
    template
    <   typename CONTAINER_T
    ,   typename = void
    >
    struct
is_appendable_at_end : std::false_type {}   // not by default
;
// but when
// having methods
// * push_back()
// * emplace_back()
// * back()
    template
    <   typename CONTAINER_T/*, specialized*/
    >
    struct
is_appendable_at_end
    <   CONTAINER_T
    ,   std::void_t
        <   decltype( std::declval<CONTAINER_T>().push_back(  std::declval<typename CONTAINER_T::value_type const&>()) )
        ,   decltype( std::declval<CONTAINER_T>().emplace_back() )
        ,   decltype( std::declval<CONTAINER_T>().back() )
        >
    > : std::true_type {}  // is_appendable_at_end is true
;
// but when
// having methods push_back() emplace_back() and back(),  notice difference with prior is CONTAINER_T`*` `->`   i.s.o  `.`  TODO can this be in one template specialization?
    template
    <   typename CONTAINER_T/*, specialized*/
    >
    struct
is_appendable_at_end
    <CONTAINER_T
    ,   std::void_t
        <   decltype( std::declval<CONTAINER_T*>()->push_back() )
        ,   decltype( std::declval<CONTAINER_T*>()->emplace_back() )
        ,   decltype( std::declval<CONTAINER_T*>()->back() )
        >
    > : std::true_type {}  // is_appendable_at_end is true
;


////////// <<
    template
    <   typename S
    ,   typename T
    , /*common*/typename = void>
    struct
is_to_stream_writable /*unspecialized common*/ : std::false_type {}
;
    template
    <   typename S
    ,   typename T
    /*specialized*/
    >
    struct // detects presense of: operator << (...)
is_to_stream_writable
    <   S
    ,   T
    ,   std::void_t
        <   decltype( std::declval<S&>()    <<     std::declval<T>() )
        >
    > : std::true_type {}
;
    template
    <   typename S
    ,   typename T
    >
    inline constexpr bool
is_to_stream_writable_v = is_to_stream_writable<S,T>::value
;
////////// >>
    template
    <   typename S
    ,   typename Ref_T        /*  actual T& to formal Ref_T */
    ,   /*common*/typename = void
    >
    struct
is_from_stream_readable /*unspecialized common*/ : std::false_type {}
;
    template
    <   typename S
    ,   typename Ref_T
    /*specialized*/
    >
    struct// detects presense of: operator >> (...)
is_from_stream_readable
    <   S
    ,   Ref_T
    ,   std::void_t
        <   decltype( std::declval<S&>()   >>    std::declval<Ref_T>() )
        >
    > : std::true_type {}
;
    template
    <   typename S
    ,   typename T
    >
    inline constexpr bool
is_from_stream_readable_v = is_from_stream_readable<S,T>::value
;

//////// compbined detection << >>
    template
    <   typename S
    ,   typename T
    >   struct          // detects presense any of:    operator << (...)           operator >> (...)
is_from_to_stream_readable_writable: std::conjunction< is_to_stream_writable<S,T>, is_from_stream_readable<S,T&> > {}
;
    template
    <   typename S
    ,   typename T
    >
    inline constexpr bool
is_from_to_stream_readable_writable_v  = is_from_to_stream_readable_writable<S,T>::value
;

} // namespace cpx::util

#endif // TYPE_TRAITS_
