#pragma once
#include "common.h"
#include <vector>
#include <string>

string loadAdminPassword();
void saveAdminPassword(const string& password);
bool adminLogin(int triesLeft);