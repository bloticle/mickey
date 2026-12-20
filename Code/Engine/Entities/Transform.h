#pragma once

struct Point { float x,y,z; };
struct Matrix { float elements[9]; };
struct Transform { Matrix rotation; Point translation; float scale; };
