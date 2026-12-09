/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004419f0 FUN_004419f0
 * Signature and identifiers may be inferred. Body: 004419f0-00441a26
 * Decompiler message: 
 */

void FUN_004419f0(undefined4 *param_1)

{
  undefined4 *puVar1;
  BOOL BVar2;
  
  while (param_1 != (undefined4 *)0x0) {
    BVar2 = IsWindow((HWND)param_1[1]);
    if (BVar2 != 0) {
      EnableWindow((HWND)param_1[1],-1);
    }
    puVar1 = (undefined4 *)*param_1;
    FUN_0040271c((int)param_1);
    param_1 = puVar1;
  }
  return;
}

