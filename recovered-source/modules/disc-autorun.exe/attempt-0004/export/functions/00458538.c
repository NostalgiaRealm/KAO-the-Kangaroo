/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00458538 reviewed_launcher_00458538
 * Signature and identifiers may be inferred. Body: 00458538-0045864a;00458652-00458660
 * Decompiler message: 
 */

void reviewed_launcher_00458538(int *param_1)

{
  byte bVar1;
  BYTE BVar2;
  HWND pHVar3;
  undefined4 uVar4;
  undefined4 *in_FS_OFFSET;
  UINT UVar5;
  WPARAM WVar6;
  LPARAM LVar7;
  undefined1 uStack_a;
  undefined1 uStack_9;
  int *piStack_8;
  
  piStack_8 = param_1;
  bVar1 = FUN_00424734(param_1);
  FUN_00424bdc(piStack_8);
  if ((PTR_DAT_0047cde8[8] != '\0') && (*(short *)(PTR_DAT_0047cde8 + 4) != 0x11)) {
    BVar2 = FUN_0041de08();
    FUN_004171d8((int *)piStack_8[0x16],BVar2);
  }
  LVar7 = 0x2c0001;
  WVar6 = 0;
  UVar5 = 0x445;
  pHVar3 = (HWND)FUN_00432394(piStack_8);
  SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  LVar7 = FUN_004169e8(piStack_8[0x18]);
  WVar6 = 0;
  UVar5 = 0x443;
  pHVar3 = (HWND)FUN_00432394(piStack_8);
  SendMessageA(pHVar3,UVar5,WVar6,LVar7);
  if (piStack_8[0x8d] != 0) {
    uVar4 = FUN_00458a2c((int)piStack_8);
    uStack_9 = (undefined1)uVar4;
    FUN_004113d4((int *)piStack_8[0x8d],&uStack_a,1);
    FUN_00458a38((int)piStack_8,uStack_a);
    uVar4 = *in_FS_OFFSET;
    *in_FS_OFFSET = &stack0xffffffe8;
    (**(code **)(*(int *)piStack_8[0x8c] + 0x5c))((int *)piStack_8[0x8c],piStack_8[0x8d]);
    FUN_00402e44((int *)piStack_8[0x8d]);
    piStack_8[0x8d] = 0;
    *in_FS_OFFSET = uVar4;
    FUN_00458a38((int)piStack_8,uStack_9);
    return;
  }
  FUN_0042476c(piStack_8,bVar1);
  return;
}

