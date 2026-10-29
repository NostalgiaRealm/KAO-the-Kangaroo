/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00425ef8 reviewed_launcher_00425ef8
 * Signature and identifiers may be inferred. Body: 00425ef8-00425f1d
 * Decompiler message: 
 */

void reviewed_launcher_00425ef8(int *param_1)

{
  reviewed_launcher_0042db38(param_1);
  if ((*PTR_DAT_0047cbc0 == '\0') && (*(byte *)((int)param_1 + 0x1fa) < 2)) {
    (**(code **)(*param_1 + 0x74))();
  }
  return;
}

