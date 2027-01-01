#include <bit>
class Bitmask9{
public:
    static constexpr uint16_t FULL = (1u << 9) - 1;

    // Initialization
    constexpr Bitmask9() = default;
    constexpr Bitmask9(uint16_t value) : mask(value & FULL) {}

    // Set / clear / toggle
    constexpr void set(int i) {
        mask |= (1u << i);
    }

    constexpr void reset(int i) {
        mask &= ~(1u << i);
    }

    constexpr void flip(int i) {
        mask ^= (1u << i);
    }

    constexpr void reset() {
        mask = 0;
    }

    constexpr void set() {
        mask = FULL;
    }

    // Access
    constexpr bool operator[](int i) const {
        return mask & (1u << i);
    }

    constexpr bool empty() const {
        return mask == 0;
    }

    constexpr int count() const {
        return std::popcount(mask);
    }
    constexpr bool single() const {
        return std::has_single_bit(mask);
    }

    constexpr int first() const {
        return mask ? std::countr_zero(mask) : -1;
    }

    // Bitwise operations
    constexpr Bitmask9 operator&(Bitmask9 b) const {
        return mask & b.mask;
    }

    constexpr Bitmask9 operator|(Bitmask9 b) const {
        return mask | b.mask;
    }

    constexpr Bitmask9 operator^(Bitmask9 b) const {
        return mask ^ b.mask;
    }

    constexpr Bitmask9 operator~() const {
        return (~mask) & FULL;
    }

    constexpr Bitmask9& operator&=(Bitmask9 b) {
        mask &= b.mask;
        return *this;
    }

    constexpr Bitmask9& operator|=(Bitmask9 b) {
        mask |= b.mask;
        return *this;
    }

    constexpr Bitmask9& operator^=(Bitmask9 b) {
        mask ^= b.mask;
        return *this;
    }

private:
    uint16_t mask = 0;

};
