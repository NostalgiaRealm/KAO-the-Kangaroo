/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004542c8 FUN_004542c8
 * Signature and identifiers may be inferred. Body: 004542c8-0045430e
 * Decompiler message: 
 */

void FUN_004542c8(int *param_1,uint param_2,char param_3)

{
  bool bVar1;
  HWND pHVar2;
  uint uVar3;
  int iVar4;
  
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    iVar4 = -0x10;
    pHVar2 = (HWND)FUN_00432394(param_1);
    uVar3 = GetWindowLongA(pHVar2,iVar4);
    if (param_3 == '\0') {
      uVar3 = uVar3 & ~param_2;
    }
    else {
      uVar3 = uVar3 | param_2;
    }
    iVar4 = -0x10;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SetWindowLongA(pHVar2,iVar4,uVar3);
  }
  return;
}

