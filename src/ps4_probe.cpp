// Freestanding architecture probe only; this is not a PS4 executable.
extern "C" int gts2_ps4_abi_probe(int value) {
    return value * 2 + 1;
}
