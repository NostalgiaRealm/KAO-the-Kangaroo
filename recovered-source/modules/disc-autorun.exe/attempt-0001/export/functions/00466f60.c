/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00466f60 FUN_00466f60
 * Signature and identifiers may be inferred. Body: 00466f60-00466fa5
 * Decompiler message: 
 */

void FUN_00466f60(int param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = (int *)(param_1 + 0x40);
  do {
    if (*piVar1 != 0) {
      *(undefined4 *)(*piVar1 + 0x80) = param_2;
    }
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  piVar1 = (int *)(param_1 + 0x50);
  do {
    if (*piVar1 != 0) {
      *(undefined4 *)(*piVar1 + 0x111) = param_2;
    }
    if (piVar1[4] != 0) {
      *(undefined4 *)(piVar1[4] + 0x111) = param_2;
    }
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 1;
  } while (iVar2 < 4);
  return;
}

