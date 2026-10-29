/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042e3e0 reviewed_launcher_0042e3e0
 * Signature and identifiers may be inferred. Body: 0042e3e0-0042e3fc
 * Decompiler message: 
 */

void reviewed_launcher_0042e3e0(int *param_1,undefined4 param_2)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x2c))();
  if (cVar1 != '\0') {
    *(undefined4 *)(param_1[8] + 0x150) = param_2;
  }
  return;
}

