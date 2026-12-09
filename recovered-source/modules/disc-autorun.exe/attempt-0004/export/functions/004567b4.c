/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004567b4 reviewed_launcher_004567b4
 * Signature and identifiers may be inferred. Body: 004567b4-00456892
 * Decompiler message: 
 */

void reviewed_launcher_004567b4(int *param_1)

{
  bool bVar1;
  HWND pHVar2;
  UINT UVar3;
  WPARAM WVar4;
  LPARAM LVar5;
  int iVar6;
  
  FUN_0042f584(param_1);
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    LVar5 = 0;
    WVar4 = param_1[0x7f];
    UVar3 = 0x41b;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,LVar5);
    iVar6 = param_1[0x7d];
    WVar4 = 0;
    UVar3 = 0x417;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,iVar6);
    iVar6 = param_1[0x7e];
    WVar4 = 0;
    UVar3 = 0x415;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,iVar6);
    iVar6 = param_1[0x81];
    WVar4 = 0;
    UVar3 = 0x407;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,iVar6);
    iVar6 = param_1[0x82];
    WVar4 = 0;
    UVar3 = 0x408;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,iVar6);
    FUN_00456c58(param_1);
    iVar6 = param_1[0x84];
    WVar4 = 1;
    UVar3 = 0x405;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,iVar6);
    LVar5 = 1;
    WVar4 = param_1[0x83];
    UVar3 = 0x414;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SendMessageA(pHVar2,UVar3,WVar4,LVar5);
  }
  return;
}

