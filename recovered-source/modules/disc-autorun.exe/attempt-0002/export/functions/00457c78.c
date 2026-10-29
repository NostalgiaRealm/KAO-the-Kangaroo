/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457c78 FUN_00457c78
 * Signature and identifiers may be inferred. Body: 00457c78-00457cd0
 * Decompiler message: 
 */

void FUN_00457c78(int param_1,char param_2)

{
  int *piVar1;
  HWND pHVar2;
  uint uVar3;
  UINT UVar4;
  WPARAM WVar5;
  LPARAM LVar6;
  
  piVar1 = *(int **)(param_1 + 0xc);
  if (param_2 == '\0') {
    LVar6 = 0;
    WVar5 = 0;
    UVar4 = 0x43b;
    pHVar2 = (HWND)FUN_00432394(piVar1);
    uVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
    uVar3 = uVar3 & 0xfffffffe;
  }
  else {
    LVar6 = 0;
    WVar5 = 0;
    UVar4 = 0x43b;
    pHVar2 = (HWND)FUN_00432394(piVar1);
    uVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
    uVar3 = uVar3 | 1;
  }
  WVar5 = 0;
  UVar4 = 0x445;
  pHVar2 = (HWND)FUN_00432394(piVar1);
  SendMessageA(pHVar2,UVar4,WVar5,uVar3);
  return;
}

