/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004317f0 FUN_004317f0
 * Signature and identifiers may be inferred. Body: 004317f0-0043185f
 * Decompiler message: 
 */

void FUN_004317f0(int *param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  LPCSTR pCVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  UINT UVar3;
  
  if (PTR_DAT_0047cde8[9] != '\0') {
    uVar1 = FUN_0042c89c((int)param_1);
    param_3 = extraout_ECX;
    param_2 = extraout_EDX;
    if ((char)uVar1 == '\0') {
      if (*(int *)(*(int *)PTR_DAT_0047cc8c + 0x30) != 0) {
        UVar3 = 1;
        pCVar2 = FUN_00403f2c(*(undefined **)(*(int *)PTR_DAT_0047cc8c + 0x30));
        LoadKeyboardLayoutA(pCVar2,UVar3);
        param_3 = extraout_ECX_01;
        param_2 = extraout_EDX_01;
      }
    }
    else if (*(int *)(*(int *)PTR_DAT_0047cc8c + 0x2c) != 0) {
      UVar3 = 1;
      pCVar2 = FUN_00403f2c(*(undefined **)(*(int *)PTR_DAT_0047cc8c + 0x2c));
      LoadKeyboardLayoutA(pCVar2,UVar3);
      param_3 = extraout_ECX_00;
      param_2 = extraout_EDX_00;
    }
  }
  FUN_00403020(param_1,param_2,param_3);
  return;
}

