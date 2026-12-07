//
// Created by IT on 05/12/2026.
//

#ifndef CS213_ASSIGNMENT3_NUMERICAL_GAME_H
#define CS213_ASSIGNMENT3_NUMERICAL_GAME_H

#endif //CS213_ASSIGNMENT3_NUMERICAL_GAME_H
#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <array>
#include <vector>
#include <optional> // ترجع قيمه او لا

class NumericalBoard : public bgf::Board<int> {
private:
    bool has_15_line() const; // فح مجموع الارقام صف اوعمود او قطر

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;      //تسجيل الحركه مع التاكد
    bool undo_move(const bgf::Move<int>& move) override;         //التراجع عن الحركه
    bool is_win(const bgf::Player<int>& player) const override;  //حاله الفوز
    bool is_draw(const bgf::Player<int>& player) const override; //حاله التعادل

    std::unique_ptr<bgf::Board<int>> clone() const override;                //انشاء نسخه من اللوحه
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override; //فح الحركات المتاحه
};

class NumericalUI : public bgf::ConsoleUI<int> {
public:
    NumericalUI();
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(    // طلب الرقم والصف والعمود
        const bgf::Player<int>& player               // optional علشان لو القيمه غير صحيحه
    ) override;
};
