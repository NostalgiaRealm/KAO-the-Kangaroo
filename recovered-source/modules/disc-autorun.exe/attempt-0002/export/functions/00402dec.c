/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402dec FUN_00402dec
 * Signature and identifiers may be inferred. Body: 00402dec-00402e10
 * Decompiler message: 
 */

void FUN_00402dec(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = param_1;
  do {
    iVar1 = *(int *)(*piVar2 + -0x40);
    piVar2 = *(int **)(*piVar2 + -0x24);
    if (iVar1 != 0) {
      FUN_004043f8((int)param_1,iVar1);
    }
  } while (piVar2 != (int *)0x0);
  FUN_0040271c((int)param_1);
  return;
}

