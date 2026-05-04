#pragma once

#define PGMLARGMEMALIGN     __attribute__((aligned(4)))
#define PGMMEM              __attribute__((section(".rodata"))) PGMLARGMEMALIGN
