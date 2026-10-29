/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00457eb0 reviewed_launcher_00457eb0
 * Signature and identifiers may be inferred. Body: 00457eb0-00457fe2
 * Decompiler message: 
 */

void reviewed_launcher_00457eb0(int param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  HWND pHVar3;
  int *piVar4;
  WPARAM WVar5;
  undefined4 *in_FS_OFFSET;
  UINT UVar6;
  WPARAM wParam;
  int ***pppiVar7;
  undefined4 uStack_48;
  undefined1 *puStack_44;
  undefined1 *puStack_40;
  undefined4 uStack_3c;
  undefined1 *puStack_38;
  undefined1 *puStack_34;
  undefined4 *puStack_24;
  int **ppiStack_20;
  int iStack_1c;
  undefined1 *puStack_18;
  int *piStack_14;
  int *piStack_10;
  int *piStack_c;
  int iStack_8;
  
  puStack_34 = &stack0xfffffffc;
  puStack_24 = (undefined4 *)0x0;
  puStack_38 = &LAB_00458000;
  uStack_3c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_3c;
  piStack_14 = *(int **)(param_1 + 0x14);
  puVar1 = &stack0xfffffffc;
  piStack_c = param_2;
  iStack_8 = param_1;
  if (piStack_14 == (int *)0x0) {
    puStack_40 = (undefined1 *)0x457ef6;
    piStack_14 = (int *)FUN_00402e14(*(int **)(*(int *)(param_1 + 0xc) + 0x244),'\x01',0);
    puVar1 = puStack_34;
  }
  puStack_34 = puVar1;
  piStack_10 = piStack_14;
  puStack_44 = &LAB_00457fe3;
  uStack_48 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_48;
  ppiStack_20 = &piStack_10;
  puStack_18 = &LAB_00457dbc;
  iStack_1c = 0;
  puStack_40 = &stack0xfffffffc;
  uVar2 = FUN_00411380(param_2);
  if (*(char *)(iStack_8 + 0x10) == '\0') {
    WVar5 = 2;
  }
  else {
    WVar5 = 1;
  }
  pppiVar7 = &ppiStack_20;
  UVar6 = 0x449;
  wParam = WVar5;
  pHVar3 = (HWND)FUN_00432394(*(int **)(iStack_8 + 0xc));
  SendMessageA(pHVar3,UVar6,wParam,(LPARAM)pppiVar7);
  if ((WVar5 == 2) && (iStack_1c != 0)) {
    FUN_00411390(param_2,uVar2);
    if (*(char *)(iStack_8 + 0x10) == '\0') {
      WVar5 = 1;
    }
    else {
      WVar5 = 2;
    }
    pppiVar7 = &ppiStack_20;
    UVar6 = 0x449;
    pHVar3 = (HWND)FUN_00432394(*(int **)(iStack_8 + 0xc));
    SendMessageA(pHVar3,UVar6,WVar5,(LPARAM)pppiVar7);
    if (iStack_1c != 0) {
      FUN_0040545c((undefined4 *)PTR_PTR_0047cca0,(int *)&puStack_24);
      piVar4 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',puStack_24);
      FUN_0040359c(piVar4);
    }
  }
  *in_FS_OFFSET = uStack_48;
  puStack_40 = &LAB_00457fea;
  if (*(int *)(iStack_8 + 0x14) == 0) {
    puStack_44 = (undefined1 *)0x457fe2;
    FUN_00402e44(piStack_14);
  }
  return;
}

