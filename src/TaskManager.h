#pragma once
#include "AWindow.h"

class TaskManager : public AWindow {
public:
    TaskManager();
    void draw() override;

private:
    int selectedRow = -1;
};