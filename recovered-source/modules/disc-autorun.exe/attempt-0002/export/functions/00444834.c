/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00444834 FUN_00444834
 * Signature and identifiers may be inferred. Body: 00444834-004448c8
 * Decompiler message: 
 */

void FUN_00444834(int *param_1,int param_2,uint param_3)

{
  bool bVar1;
  HWND pHVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint dwNewLong;
  uint local_10;
  
  local_10 = param_3;
  FUN_00443270(param_1,param_2);
  bVar1 = FUN_00432690((int)param_1);
  if (bVar1) {
    iVar6 = -0x14;
    pHVar2 = (HWND)FUN_00432394(param_1);
    local_10 = GetWindowLongA(pHVar2,iVar6);
    local_10 = local_10 & 0xffff8fff;
    FUN_0042f3f0(param_1,&local_10);
    iVar6 = -0x14;
    dwNewLong = local_10;
    pHVar2 = (HWND)FUN_00432394(param_1);
    SetWindowLongA(pHVar2,iVar6,dwNewLong);
  }
  iVar6 = FUN_00414904((int)param_1);
  if (-1 < iVar6 + -1) {
    iVar5 = 0;
    do {
      piVar3 = (int *)FUN_004148d8((int)param_1,iVar5);
      uVar4 = FUN_00402fbc(piVar3,(int)&LAB_00439a34);
      if ((char)uVar4 != '\0') {
        piVar3 = (int *)FUN_004148d8((int)param_1,iVar5);
        FUN_0043e74c(piVar3);
      }
      iVar5 = iVar5 + 1;
      iVar6 = iVar6 + -1;
    } while (iVar6 != 0);
  }
  return;
}

