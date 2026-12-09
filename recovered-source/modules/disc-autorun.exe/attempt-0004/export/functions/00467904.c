/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467904 FUN_00467904
 * Signature and identifiers may be inferred. Body: 00467904-0046797b
 * Decompiler message: 
 */

void FUN_00467904(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  FUN_0046720c(param_1,0xd8);
  iVar1 = 0;
  piVar2 = param_1 + 0x10;
  do {
    if (*piVar2 != 0) {
      FUN_00467258(param_1,iVar1);
    }
    iVar1 = iVar1 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar1 < 4);
  if (param_1[0x2b] == 0) {
    iVar1 = 0;
    piVar2 = param_1 + 0x14;
    do {
      if (*piVar2 != 0) {
        FUN_00467334(param_1,iVar1,0);
      }
      if (piVar2[4] != 0) {
        FUN_00467334(param_1,iVar1,1);
      }
      iVar1 = iVar1 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar1 < 4);
  }
  FUN_0046720c(param_1,0xd9);
  return;
}

