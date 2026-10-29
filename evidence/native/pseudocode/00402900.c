// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402900

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0045d030(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uStack_58;
  undefined4 uStack_48;
  undefined2 uStack_44;
  undefined2 uStack_42;
  undefined2 uStack_40;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_4;
  
  if (DAT_00563d20 != 0) {
    uStack_14 = 0;
    uStack_10 = 0;
    uStack_c = 0;
    uStack_44 = 0;
    uStack_42 = 0;
    uStack_40 = 0;
    uStack_4 = 0x3f800000;
    uStack_48 = 0x24;
    uStack_58 = 0;
    iVar4 = DAT_00563d20;
    if (*(int *)(DAT_00563d20 + 0x800) != 0) {
      do {
        iVar1 = *(int *)(iVar4 + uStack_58 * 4);
        if (param_1 == 0) {
          uVar2 = thunk_FUN_00413dd0(iVar1 + 0x20,0);
          uVar3 = thunk_FUN_004136d0(iVar1 + 0x20,0,(DAT_00557d3c >> 3) % uVar2,0,
                                     ((DAT_00557d3c >> 3) + 1) % uVar2,
                                     (float)(DAT_00557d3c & 7) * _DAT_004c76ac,&uStack_48,0,1);
          *(undefined4 *)(iVar1 + 0xe4) = uVar3;
          iVar4 = DAT_00563d20;
        }
        else if (*(int *)(iVar1 + 0xe4) != 0) {
          thunk_FUN_00413f60(iVar1 + 0x20,0,0xff,2);
          iVar4 = DAT_00563d20;
        }
        uStack_58 = uStack_58 + 1;
      } while (uStack_58 < *(uint *)(iVar4 + 0x800));
    }
  }
  return;
}


