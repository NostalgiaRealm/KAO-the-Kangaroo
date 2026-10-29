/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045f188 FUN_0045f188
 * Signature and identifiers may be inferred. Body: 0045f188-0045f2f5
 * Decompiler message: 
 */

void FUN_0045f188(int param_1)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iStack_20;
  int iStack_1c;
  int *local_18;
  char *pcStack_14;
  
  if (*(int *)(param_1 + 0x54) == 1) {
    local_18 = (int *)0x1fe;
    *(undefined4 *)(*(int *)(param_1 + 0x1be) + 0x1c) = 1;
  }
  else {
    local_18 = (int *)0x0;
    *(undefined4 *)(*(int *)(param_1 + 0x1be) + 0x1c) = 0;
  }
  iVar2 = *(int *)(param_1 + 0x74);
  uVar4 = (**(code **)(*(int *)(param_1 + 4) + 8))(param_1,1,(int)local_18 + 0x100);
  *(undefined4 *)(param_1 + 0x18) = uVar4;
  iStack_20 = *(int *)(param_1 + 0x14);
  local_18 = (int *)(param_1 + 0x20);
  for (iVar10 = 0; iVar10 < *(int *)(iVar2 + 0x74); iVar10 = iVar10 + 1) {
    iVar8 = *local_18;
    iStack_20 = iStack_20 / iVar8;
    if (iStack_1c != 0) {
      piVar1 = (int *)(*(int *)(param_1 + 0x18) + iVar10 * 4);
      *piVar1 = *piVar1 + 0xff;
    }
    iVar9 = 0;
    pcVar3 = *(char **)(*(int *)(param_1 + 0x18) + iVar10 * 4);
    iVar5 = FUN_0045efb0(iVar2,iVar10,0,iVar8 + -1);
    iVar7 = 0;
    pcStack_14 = pcVar3;
    do {
      while (iVar5 < iVar7) {
        iVar9 = iVar9 + 1;
        iVar5 = FUN_0045efb0(iVar2,iVar10,iVar9,iVar8 + -1);
      }
      *pcStack_14 = (char)iVar9 * (char)iStack_20;
      iVar7 = iVar7 + 1;
      pcStack_14 = pcStack_14 + 1;
    } while (iVar7 < 0x100);
    if (iStack_1c != 0) {
      iVar8 = 1;
      pcVar6 = pcVar3 + 0x100;
      do {
        iVar5 = -iVar8;
        iVar8 = iVar8 + 1;
        pcVar3[iVar5] = *pcVar3;
        *pcVar6 = pcVar3[0xff];
        pcVar6 = pcVar6 + 1;
      } while (iVar8 < 0x100);
    }
    local_18 = local_18 + 1;
  }
  return;
}

