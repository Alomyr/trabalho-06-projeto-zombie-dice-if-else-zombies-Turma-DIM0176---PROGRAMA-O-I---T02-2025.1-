#include "zdie.hpp"

#include <vector>
#include <random>
#include <algorithm>

/// @brief Rolls the die and returns a random face.
char ZDie::roll() {
    std::random_device rd;
    std::mt19937 gen(rd());  // Random number generator using Mersenne Twister
    std::uniform_int_distribution<> dist(0, m_str_faces.size() - 1);  // Uniform distribution

    return m_str_faces[dist(gen)];
}

/// @brief Returns the string representing the die faces.
std::string ZDie::get_faces() {
    return this->m_str_faces;
}

/// @brief Shuffles the current dice bag randomly.
void DiceBag::shuffle_bag() {
    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(this->m_dice_bag.begin(), this->m_dice_bag.end(), g);
}

/// @brief Draws a number (n) of dice from the bag and returns them.
std::vector<ZDie> DiceBag::draw_faces(size_t n) {
    this->shuffle_bag();

    std::vector<ZDie> output;
    for(size_t i{0}; i < n; ++i) {
        output.push_back(this->m_dice_bag.back());
        this->m_dice_bag.pop_back();
    }

    return output;
}

/// @brief Returns the current number of dice in the bag.
size_t DiceBag::get_size() { return this->m_dice_bag.size(); }

/// @brief Resets the dice bag to its original state.
void DiceBag::reset_bag() {
    this->m_dice_bag = this->m_original_bag;
}

/// @brief Returns a single die to the dice bag.
void DiceBag::return_die(ZDie die) {
    this->m_dice_bag.push_back(die);
}

/// @brief Returns all drawn dice back to the dice bag and shuffles them.
void DiceBag::return_all_dice() {
    this->m_dice_bag = this->m_original_bag;
    this->shuffle_bag(); 
}

/// @brief Maps each DiceType to its corresponding emoji for display.
std::unordered_map<DiceType, std::string> map_dice_to_emoji = {
    {DiceType::WEAK, "🟩"},
    {DiceType::STRONG, "🟨"},
    {DiceType::TOUGH, "🟥"}
};

/// @brief Maps each FaceType to its corresponding emoji for display.
std::unordered_map<FaceType, std::string> map_face_to_emoji = {
    {FaceType::BRAIN, "🧠"},
    {FaceType::SHOT, "💥"},
    {FaceType::FOOTPRINT, "👣"}
};