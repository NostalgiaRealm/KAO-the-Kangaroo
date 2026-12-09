/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004aa480 FUN_004aa480
 * Signature and identifiers may be inferred. Body: 004aa480-004aa7b6
 * Decompiler message: 
 */

void FUN_004aa480(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  undefined4 uVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined1 local_40 [64];
  
  thunk_FUN_00426e90(s___Render_MAX_object____s__004dfd38,param_1 + 0x98);
  iVar2 = *(int *)(param_1 + 0x18c);
  bVar5 = *(int *)(param_1 + 0x19c) == 0;
  if (param_2 != 0) {
    if ((*(int *)(param_1 + 0x108) == 0xff) && (*(int *)(iVar2 + 0xac) == 0)) {
      return;
    }
    goto LAB_004aa604;
  }
  if (*(int *)(param_1 + 0x90) != 0) {
    thunk_FUN_0042db20(local_40,(float)*(int *)(param_1 + 0x94));
    thunk_FUN_0042cbd0(local_40,local_40,&DAT_0057d728);
  }
  (**(code **)(param_1 + 0x20))(param_1,1);
  if (*(int *)(param_1 + 0x6c) < 0) {
    if ((*(byte *)(param_1 + 0x34) & 0x10) == 0) {
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                         &DAT_0057d728,*(undefined4 *)(param_1 + 0x44));
      if (*(int *)(param_1 + 0x90) != 0) {
        uVar8 = *(undefined4 *)(param_1 + 0x44);
        puVar7 = *(undefined **)(param_1 + 0x38);
        uVar6 = *(undefined4 *)(param_1 + 0x40);
        goto LAB_004aa5d0;
      }
    }
    else {
      thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),*(undefined4 *)(param_1 + 0x38),
                         &DAT_0057d728,*(undefined4 *)(param_1 + 0x44));
      thunk_FUN_004a8a60(&DAT_006357b0,param_1);
      if (*(int *)(param_1 + 0x90) != 0) {
        uVar8 = *(undefined4 *)(param_1 + 0x44);
        puVar7 = *(undefined **)(param_1 + 0x38);
        uVar6 = *(undefined4 *)(param_1 + 0x40);
LAB_004aa5d0:
        thunk_FUN_00494f00(uVar6,puVar7,local_40,uVar8);
      }
    }
  }
  else {
    thunk_FUN_004a8e20(&DAT_006357b0,param_1,DAT_00557d3c - *(int *)(param_1 + 0x6c));
    thunk_FUN_00494f00(*(undefined4 *)(param_1 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                       *(undefined4 *)(param_1 + 0x48));
    if (*(int *)(param_1 + 0x90) != 0) {
      uVar8 = *(undefined4 *)(param_1 + 0x48);
      uVar6 = *(undefined4 *)(param_1 + 0x40);
      puVar7 = &DAT_006357b0;
      goto LAB_004aa5d0;
    }
  }
  if (*(int *)(param_1 + 0x108) < 0xff) {
    return;
  }
LAB_004aa604:
  (*DAT_005ccda8)(5,-(param_2 != 0) & 2);
  if (*(int *)(param_1 + 0x6c) < 0) {
    if ((*(byte *)(param_1 + 0x34) & 0x10) == 0) {
      *(undefined4 *)(*(int *)(param_1 + 0x18c) + 0x18) = *(undefined4 *)(param_1 + 0x3c);
      if (*(int *)(param_1 + 0x90) == 0) {
        uVar4 = 0;
        if (*(int *)(param_1 + 0x44) != 0) {
          iVar2 = 0;
          do {
            iVar1 = uVar4 * 4;
            uVar4 = uVar4 + 1;
            *(undefined4 *)(iVar2 + 0x1c + *(int *)(param_1 + 0x3c)) =
                 *(undefined4 *)(*(int *)(param_1 + 0x11c) + iVar1);
            iVar2 = iVar2 + 0x20;
          } while (uVar4 < *(uint *)(param_1 + 0x44));
        }
      }
      else {
        uVar4 = 0;
        if (*(int *)(param_1 + 0x44) != 0) {
          iVar2 = 0;
          do {
            iVar3 = iVar2 + 0x20;
            iVar1 = uVar4 * 4;
            uVar4 = uVar4 + 1;
            *(undefined4 *)(*(int *)(param_1 + 0x40) + -4 + iVar3) =
                 *(undefined4 *)(*(int *)(param_1 + 0x11c) + iVar1);
            *(undefined4 *)(iVar2 + 0x1c + *(int *)(param_1 + 0x3c)) =
                 *(undefined4 *)(*(int *)(param_1 + 0x40) + -4 + iVar3);
            iVar2 = iVar3;
          } while (uVar4 < *(uint *)(param_1 + 0x44));
        }
      }
      thunk_FUN_0046d8f0(param_1,0,0xff,param_2,1,0);
      if (*(int *)(param_1 + 0x90) != 0) {
        iVar2 = *(int *)(param_1 + 0x18c);
        *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)(param_1 + 0x40);
        thunk_FUN_00413f60(*(undefined4 *)(param_1 + 0x18c),1,
                           CONCAT31((int3)((uint)iVar2 >> 8),*(undefined1 *)(param_1 + 0x108)),
                           1 << ((byte)param_2 & 0x1f));
        *(undefined4 *)(*(int *)(param_1 + 0x18c) + 0x18) = *(undefined4 *)(param_1 + 0x3c);
      }
      *(undefined4 *)(*(int *)(param_1 + 0x18c) + 0x18) = 0;
    }
    else {
      (*DAT_005ccda8)(3,*(undefined4 *)(*(int *)(param_1 + 0x18c) + 0x28));
      thunk_FUN_0046d8f0(param_1,0,*(undefined1 *)(param_1 + 0x108),0,1,0);
      if (*(int *)(param_1 + 0x90) != 0) {
        thunk_FUN_0046d8f0(param_1,0,
                           CONCAT31((int3)((uint)*(int *)(param_1 + 0x90) >> 8),
                                    *(undefined1 *)(param_1 + 0x108)),0,1,1);
        return;
      }
    }
  }
  else {
    (*DAT_005ccda8)(3,*(undefined4 *)(iVar2 + 0x28));
    thunk_FUN_0046d8f0(param_1,bVar5,*(undefined1 *)(param_1 + 0x108),0,1,0);
    if (*(int *)(param_1 + 0x90) != 0) {
      thunk_FUN_0046d8f0(param_1,bVar5,*(undefined1 *)(param_1 + 0x108),0,1,0);
      return;
    }
  }
  return;
}

