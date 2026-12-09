/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004042e8 FUN_004042e8
 * Signature and identifiers may be inferred. Body: 004042e8-00404328
 * Decompiler message: 
 */

void FUN_004042e8(int *param_1,UINT param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = (undefined4 *)0x0;
  if (0 < (int)param_2) {
    puVar2 = (undefined4 *)FUN_004042d0(param_2);
    uVar1 = FUN_004042c4(*param_1);
    if (0 < (int)uVar1) {
      if ((int)param_2 < (int)uVar1) {
        uVar1 = param_2;
      }
      FUN_00402844((undefined4 *)*param_1,puVar2,uVar1 * 2);
    }
  }
  FUN_0040419c(param_1,puVar2);
  return;
}

