/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045efd4 FUN_0045efd4
 * Signature and identifiers may be inferred. Body: 0045efd4-0045f186
 * Decompiler message: 
 */

void FUN_0045efd4(int *param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 *puVar8;
  int iStack_38;
  int local_34;
  int iStack_30;
  int iStack_28;
  int *piStack_24;
  int *piStack_18;
  
  iVar1 = *(int *)((int)param_1 + 0x1be);
  iVar2 = FUN_0045ee94(param_1,(int *)(iVar1 + 0x20));
  if (param_1[0x1d] == 3) {
    iVar4 = *param_1;
    *(int *)(iVar4 + 0x18) = iVar2;
    *(undefined4 *)(iVar4 + 0x1c) = *(undefined4 *)(iVar1 + 0x20);
    *(undefined4 *)(iVar4 + 0x20) = *(undefined4 *)(iVar1 + 0x24);
    *(undefined4 *)(iVar4 + 0x24) = *(undefined4 *)(iVar1 + 0x28);
    *(undefined4 *)(*param_1 + 0x14) = 0x5d;
    (**(code **)(*param_1 + 4))(param_1,1);
  }
  else {
    iVar1 = *param_1;
    *(undefined4 *)(iVar1 + 0x14) = 0x5e;
    *(int *)(iVar1 + 0x18) = iVar2;
    (**(code **)(*param_1 + 4))(param_1,1);
  }
  iVar1 = param_1[0x1d];
  piVar3 = (int *)(**(code **)(param_1[1] + 8))(param_1,1,iVar2);
  iStack_28 = iStack_38;
  piStack_24 = param_1 + 8;
  piStack_18 = piVar3;
  for (local_34 = 0; local_34 < *(int *)(iVar1 + 0x74); local_34 = local_34 + 1) {
    iVar2 = *piStack_24;
    iVar4 = iStack_28 / iVar2;
    iStack_30 = 0;
    if (0 < iVar2) {
      do {
        iVar5 = FUN_0045ef8c(iVar1,local_34,iStack_30,iVar2 - 1);
        for (iVar7 = iStack_30 * iVar4; iVar7 < iStack_38; iVar7 = iVar7 + iStack_28) {
          iVar6 = 0;
          if (0 < iVar4) {
            do {
              puVar8 = (undefined1 *)(*piStack_18 + iVar7 + iVar6);
              iVar6 = iVar6 + 1;
              *puVar8 = (char)iVar5;
            } while (iVar6 < iVar4);
          }
        }
        iStack_30 = iStack_30 + 1;
      } while (iStack_30 < iVar2);
    }
    piStack_18 = piStack_18 + 1;
    piStack_24 = piStack_24 + 1;
    iStack_28 = iVar4;
  }
  param_1[4] = (int)piVar3;
  param_1[5] = iStack_38;
  return;
}

