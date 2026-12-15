namespace mystl {

template <typename T>
constexpr std::remove_reference_t<T>&& move(T&& t) noexcept{ // accepts forwarding reference
    return static_cast<std::remove_reference_t<T>&&>(t);
}

}
