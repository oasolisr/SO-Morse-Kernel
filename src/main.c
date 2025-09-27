#include "main.h"
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>

// EFI Image Entry Point
EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;	// Prevent compiler warning

        // Set initial text attributes
        SystemTable->ConOut->SetAttribute(SystemTable->ConOut, EFI_TEXT_ATTR(EFI_WHITE, EFI_BLACK));
        SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

        SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Press letters A–Z to hear a beep.\r\n");
        SystemTable->ConOut->OutputString(SystemTable->ConOut, u"Press ESC to reboot system.\r\n\r\n");

        EFI_INPUT_KEY key;

        while (1) {
        // Wait until a key is pressed
        while (SystemTable->ConIn->ReadKeyStroke(SystemTable->ConIn, &key) != EFI_SUCCESS)
                ;

        // If ESC pressed → reboot (cold reset)
        if (key.UnicodeChar == 0 && key.ScanCode == 0x17) { // ESC in UEFI Scan Codes
                SystemTable->RuntimeServices->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        }

        // If the key is an alphabetic letter, beep
        if ((key.UnicodeChar >= L'a' && key.UnicodeChar <= L'z') ||
                (key.UnicodeChar >= L'A' && key.UnicodeChar <= L'Z')) {
                SystemTable->ConOut->OutputString(SystemTable->ConOut, u"\a");
        }
        }

        return EFI_SUCCESS; // Should never reach here
}

static void beep(UINT32 frequency, UINT32 duration_us) {
    UINT32 div = 1193180 / frequency;

    // Program PIT channel 2
    __outbyte(0x43, 0xB6);
    __outbyte(0x42, div & 0xFF);
    __outbyte(0x42, (div >> 8) & 0xFF);

    // Enable speaker
    UINT8 tmp = __inbyte(0x61);
    if ((tmp & 3) != 3)
        __outbyte(0x61, tmp | 3);

    // Wait
    gBS->Stall(duration_us);

    // Disable speaker
    tmp = __inbyte(0x61) & 0xFC;
    __outbyte(0x61, tmp);
}