/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00456c58 FUN_00456c58
 * Signature and identifiers may be inferred. Body: 00456c58-00456cb9
 * Decompiler message: 
 */

void FUN_00456c58(int *param_1)

{
  bool bVar1;
  undefined2 extraout_var;
  HWND pHVar2;
  uint lParam;
  undefined2 extraout_var_00;
  UINT UVar3;
  WPARAM WVar4;
  LPARAM lParam_00;
  
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    if ((param_1[0x85] == 0) && (param_1[0x86] == 0)) {
      lParam_00 = 0;
      WVar4 = 1;
      UVar3 = 0x413;
      pHVar2 = (HWND)FUN_00432394(param_1);
      SendMessageA(pHVar2,UVar3,WVar4,lParam_00);
    }
    else {
      lParam = FUN_00406d84(CONCAT22(extraout_var,(short)param_1[0x85]),
                            CONCAT22(extraout_var_00,(short)param_1[0x86]));
      WVar4 = 1;
      UVar3 = 0x40a;
      pHVar2 = (HWND)FUN_00432394(param_1);
      SendMessageA(pHVar2,UVar3,WVar4,lParam);
    }
  }
  return;
}

