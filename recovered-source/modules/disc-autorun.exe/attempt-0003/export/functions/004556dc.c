/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004556dc reviewed_launcher_004556dc
 * Signature and identifiers may be inferred. Body: 004556dc-00455727
 * Decompiler message: 
 */

void reviewed_launcher_004556dc(int *param_1,char param_2)

{
  int iVar1;
  int *piVar2;
  byte extraout_DL;
  
  piVar2 = FUN_004031a4(param_1,param_2);
  iVar1 = piVar2[0x7d];
  if (iVar1 != 0) {
    if (piVar2 == *(int **)(iVar1 + 0x24c)) {
      *(undefined4 *)(iVar1 + 0x24c) = 0;
    }
    FUN_00456080((int *)piVar2[0x7d],piVar2);
  }
  FUN_0042e51c(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00403194(piVar2);
  }
  return;
}

