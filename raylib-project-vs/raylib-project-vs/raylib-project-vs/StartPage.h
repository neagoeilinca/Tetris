#pragma once


class StartPage
{
private:
    int selectedOption = 0; 

public:
    void handleInput();
    int getSelectedOption() const;
    void draw() const;
};