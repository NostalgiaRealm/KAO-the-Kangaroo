/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004328e4 FUN_004328e4
 * Signature and identifiers may be inferred. Body: 004328e4-00432926
 * Decompiler message: 
 */

void FUN_004328e4(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 uVar3;
  
  piVar1 = FUN_00441ec4(param_1);
  if (piVar1 != (int *)0x0) {
    piVar2 = (int *)FUN_004327ac(param_1,0,CONCAT31((int3)((uint)extraout_ECX >> 8),1),'\0','\x01');
    uVar3 = extraout_ECX_00;
    if (piVar2 == (int *)0x0) {
      piVar2 = (int *)FUN_004327ac(param_1,0,CONCAT31((int3)((uint)extraout_ECX_00 >> 8),1),'\0',
                                   '\0');
      uVar3 = extraout_ECX_01;
    }
    if (piVar2 != (int *)0x0) {
      FUN_004458bc(piVar1,piVar2,uVar3);
    }
  }
  return;
}

