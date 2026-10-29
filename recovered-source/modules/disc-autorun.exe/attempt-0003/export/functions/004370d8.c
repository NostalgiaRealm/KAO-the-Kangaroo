/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004370d8 reviewed_launcher_004370d8
 * Signature and identifiers may be inferred. Body: 004370d8-0043712c
 * Decompiler message: 
 */

undefined4 reviewed_launcher_004370d8(int param_1,undefined4 param_2,uint param_3)

{
  char cVar1;
  uint uVar2;
  undefined4 uVar3;
  LRESULT LVar4;
  uint extraout_ECX;
  
  if ((((*(int **)(param_1 + 0x4c) == (int *)0x0) ||
       (cVar1 = FUN_00403020(*(int **)(param_1 + 0x4c),param_1,param_3), param_3 = extraout_ECX,
       cVar1 == '\0')) &&
      (uVar2 = FUN_0044b4e4(*(int *)PTR_DAT_0047cc8c,param_1,param_3), (char)uVar2 == '\0')) &&
     ((uVar3 = FUN_00414c50(param_1), (char)uVar3 == '\0' &&
      (LVar4 = FUN_004294f0(0xb03f,0,param_1), LVar4 != 1)))) {
    return 0;
  }
  return 1;
}

