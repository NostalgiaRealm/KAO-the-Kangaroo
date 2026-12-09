/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402b1c thunk_FUN_004a9f30
 * Signature and identifiers may be inferred. Body: 00402b1c-00402b20
 * Decompiler message: 
 */

void thunk_FUN_004a9f30(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  undefined4 uVar6;
  undefined *puVar7;
  undefined4 uVar8;
  uint uStack_48;
  int iStack_44;
  undefined1 auStack_40 [64];
  
  uStack_48 = 0;
  if (DAT_00635750 != 0) {
    iStack_44 = 0;
    do {
      iVar4 = iStack_44 + DAT_00635754;
      if (*(int *)(iVar4 + 0x5c) != 0) {
        thunk_FUN_00426e90(s___Render_MAX_object____s__004dfd38,iVar4 + 0x98);
        iVar2 = *(int *)(iVar4 + 0x18c);
        bVar5 = *(int *)(iVar4 + 0x19c) == 0;
        if (param_1 == 0) {
          if (*(int *)(iVar4 + 0x90) != 0) {
            thunk_FUN_0042db20(auStack_40,(float)*(int *)(iVar4 + 0x94));
            thunk_FUN_0042cbd0(auStack_40,auStack_40,&DAT_0057d728);
          }
          (**(code **)(iVar4 + 0x20))(iVar4,1);
          if (*(int *)(iVar4 + 0x6c) < 0) {
            if ((*(byte *)(iVar4 + 0x34) & 0x10) == 0) {
              thunk_FUN_00494f00(*(undefined4 *)(iVar4 + 0x3c),*(undefined4 *)(iVar4 + 0x38),
                                 &DAT_0057d728,*(undefined4 *)(iVar4 + 0x44));
              if (*(int *)(iVar4 + 0x90) != 0) {
                uVar8 = *(undefined4 *)(iVar4 + 0x44);
                puVar7 = *(undefined **)(iVar4 + 0x38);
                uVar6 = *(undefined4 *)(iVar4 + 0x40);
                goto LAB_004aa0a8;
              }
            }
            else {
              thunk_FUN_00494f00(*(undefined4 *)(iVar4 + 0x3c),*(undefined4 *)(iVar4 + 0x38),
                                 &DAT_0057d728,*(undefined4 *)(iVar4 + 0x44));
              thunk_FUN_004a8a60(&DAT_006357b0,iVar4);
              if (*(int *)(iVar4 + 0x90) != 0) {
                uVar8 = *(undefined4 *)(iVar4 + 0x44);
                puVar7 = *(undefined **)(iVar4 + 0x38);
                uVar6 = *(undefined4 *)(iVar4 + 0x40);
LAB_004aa0a8:
                thunk_FUN_00494f00(uVar6,puVar7,auStack_40,uVar8);
              }
            }
          }
          else {
            thunk_FUN_004a8e20(&DAT_006357b0,iVar4,DAT_00557d3c - *(int *)(iVar4 + 0x6c));
            thunk_FUN_00494f00(*(undefined4 *)(iVar4 + 0x3c),&DAT_006357b0,&DAT_0057d728,
                               *(undefined4 *)(iVar4 + 0x48));
            if (*(int *)(iVar4 + 0x90) != 0) {
              uVar8 = *(undefined4 *)(iVar4 + 0x48);
              uVar6 = *(undefined4 *)(iVar4 + 0x40);
              puVar7 = &DAT_006357b0;
              goto LAB_004aa0a8;
            }
          }
          if (0xfe < *(int *)(iVar4 + 0x108)) {
LAB_004aa0dc:
            (*DAT_005ccda8)(5,-(param_1 != 0) & 2);
            if (*(int *)(iVar4 + 0x6c) < 0) {
              if ((*(byte *)(iVar4 + 0x34) & 0x10) == 0) {
                *(undefined4 *)(*(int *)(iVar4 + 0x18c) + 0x18) = *(undefined4 *)(iVar4 + 0x3c);
                if (*(int *)(iVar4 + 0x90) == 0) {
                  uVar3 = 0;
                  if (*(int *)(iVar4 + 0x44) != 0) {
                    iVar2 = 0;
                    do {
                      iVar2 = iVar2 + 0x20;
                      iVar1 = uVar3 * 4;
                      uVar3 = uVar3 + 1;
                      *(undefined4 *)(*(int *)(iVar4 + 0x3c) + -4 + iVar2) =
                           *(undefined4 *)(*(int *)(iVar4 + 0x11c) + iVar1);
                    } while (uVar3 < *(uint *)(iVar4 + 0x44));
                  }
                }
                else {
                  uVar3 = 0;
                  if (*(int *)(iVar4 + 0x44) != 0) {
                    iVar2 = 0;
                    do {
                      iVar2 = iVar2 + 0x20;
                      iVar1 = uVar3 * 4;
                      uVar3 = uVar3 + 1;
                      *(undefined4 *)(*(int *)(iVar4 + 0x40) + -4 + iVar2) =
                           *(undefined4 *)(*(int *)(iVar4 + 0x11c) + iVar1);
                      *(undefined4 *)(*(int *)(iVar4 + 0x3c) + -4 + iVar2) =
                           *(undefined4 *)(*(int *)(iVar4 + 0x40) + -4 + iVar2);
                    } while (uVar3 < *(uint *)(iVar4 + 0x44));
                  }
                }
                thunk_FUN_0046d8f0(iVar4,0,0xff,param_1,1,0);
                if (*(int *)(iVar4 + 0x90) != 0) {
                  iVar2 = *(int *)(iVar4 + 0x18c);
                  *(undefined4 *)(iVar2 + 0x18) = *(undefined4 *)(iVar4 + 0x40);
                  thunk_FUN_00413f60(*(undefined4 *)(iVar4 + 0x18c),1,
                                     CONCAT31((int3)((uint)iVar2 >> 8),
                                              *(undefined1 *)(iVar4 + 0x108)),
                                     1 << ((byte)param_1 & 0x1f));
                  *(undefined4 *)(*(int *)(iVar4 + 0x18c) + 0x18) = *(undefined4 *)(iVar4 + 0x3c);
                }
                *(undefined4 *)(*(int *)(iVar4 + 0x18c) + 0x18) = 0;
              }
              else {
                (*DAT_005ccda8)(3,*(undefined4 *)(*(int *)(iVar4 + 0x18c) + 0x28));
                thunk_FUN_0046d8f0(iVar4,0,*(undefined1 *)(iVar4 + 0x108),0,1,0);
                if (*(int *)(iVar4 + 0x90) != 0) {
                  thunk_FUN_0046d8f0(iVar4,0,*(undefined1 *)(iVar4 + 0x108),0,1,1);
                }
              }
            }
            else {
              (*DAT_005ccda8)(3,*(undefined4 *)(iVar2 + 0x28));
              thunk_FUN_0046d8f0(iVar4,bVar5,*(undefined1 *)(iVar4 + 0x108),0,1,0);
              if (*(int *)(iVar4 + 0x90) != 0) {
                thunk_FUN_0046d8f0(iVar4,bVar5,*(undefined1 *)(iVar4 + 0x108),0,1,0);
              }
            }
          }
        }
        else if ((*(int *)(iVar4 + 0x108) != 0xff) || (*(int *)(iVar2 + 0xac) != 0))
        goto LAB_004aa0dc;
      }
      uStack_48 = uStack_48 + 1;
      iStack_44 = iStack_44 + 0x200;
    } while (uStack_48 < DAT_00635750);
  }
  return;
}

