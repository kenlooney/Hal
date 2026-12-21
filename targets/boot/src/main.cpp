struct Text {
    void* reset;
    unsigned long long (*print)(Text*, const char16_t*);
};
struct Table {
    char prefix[64];
    Text* output;
};
extern "C" unsigned long long efi_main(void*, Table* table) {
    auto* console = table->output;
    console->print(console, u"WELCOME! HAL IS ONLINE\r\n");
    for (;;) asm volatile("pause");
}
