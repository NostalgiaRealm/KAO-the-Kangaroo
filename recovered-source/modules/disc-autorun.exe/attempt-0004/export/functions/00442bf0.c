/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00442bf0 reviewed_launcher_00442bf0
 * Signature and identifiers may be inferred. Body: 00442bf0-00442c0d
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00442bf0(int param_1)

{
  if ((*(char *)(param_1 + 0x4c) == '\0') &&
     ((*(char *)(param_1 + 0x144) == '\0' || (*(char *)(param_1 + 0x17c) == '\0')))) {
    return 1;
  }
  return 0;
}

