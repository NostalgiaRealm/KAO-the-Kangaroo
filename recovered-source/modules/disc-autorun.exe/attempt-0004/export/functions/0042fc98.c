/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042fc98 FUN_0042fc98
 * Signature and identifiers may be inferred. Body: 0042fc98-0042fd28
 * Decompiler message: 
 */

bool FUN_0042fc98(int *param_1,undefined4 *param_2)

{
  HWND pHVar1;
  HWND pHVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  int local_1c;
  int local_18;
  int local_14 [2];
  
  pHVar1 = (HWND)FUN_00432394(param_1);
  pHVar2 = GetCapture();
  if (pHVar1 == pHVar2) {
    iVar3 = 0;
    if ((DAT_0047b7a4 != 0) && (param_1 == *(int **)(DAT_0047b7a4 + 0x24))) {
      iVar3 = DAT_0047b7a4;
    }
  }
  else {
    cVar5 = '\0';
    FUN_00406df4(param_2[2],local_14);
    iVar3 = FUN_0042fc04((int)param_1,local_14,0,cVar5);
  }
  if (iVar3 != 0) {
    local_1c = (int)*(short *)(param_2 + 2) - *(int *)(iVar3 + 0x30);
    local_18 = (int)*(short *)((int)param_2 + 10) - *(int *)(iVar3 + 0x34);
    uVar4 = FUN_00406e08((undefined2 *)&local_1c);
    uVar4 = FUN_0042d260(iVar3,*param_2,param_2[1],uVar4);
    param_2[3] = uVar4;
  }
  return iVar3 != 0;
}

