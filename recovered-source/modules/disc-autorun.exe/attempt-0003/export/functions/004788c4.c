/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004788c4 reviewed_launcher_004788c4
 * Signature and identifiers may be inferred. Body: 004788c4-004788e0
 * Decompiler message: 
 */

void reviewed_launcher_004788c4(int param_1)

{
  if (*(HMODULE *)(param_1 + 0x3d8) != (HMODULE)0x0) {
    FreeLibrary(*(HMODULE *)(param_1 + 0x3d8));
    *(undefined4 *)(param_1 + 0x3d8) = 0;
  }
  return;
}

