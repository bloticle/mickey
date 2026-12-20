#pragma once

struct UI;
extern "C" {
extern UI* ui;
void CallMovie(UI*, const char* command, const char* method, const char* argument);
}
