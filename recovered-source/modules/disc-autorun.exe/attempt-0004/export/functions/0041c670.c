/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041c670 FUN_0041c670
 * Signature and identifiers may be inferred. Body: 0041c670-0041c6b4
 * Decompiler message: 
 */

uint FUN_0041c670(int *param_1)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  
  if (param_1[0xb] == 0x20000000) {
    uVar1 = FUN_0041c554((int)param_1);
    if ((char)uVar1 == '\0') {
      iVar3 = (**(code **)(*param_1 + 0x20))();
      piVar4 = (int *)FUN_0041c4a0(param_1);
      uVar2 = FUN_00417eb0(piVar4,0,iVar3 + -1);
    }
    else {
      uVar2 = 0xffffff;
    }
  }
  else {
    uVar2 = FUN_004169e8(param_1[0xb]);
  }
  return uVar2 | 0x2000000;
}

