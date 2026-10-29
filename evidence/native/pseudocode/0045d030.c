// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0045d030

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0045d030(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  uint local_58;
  undefined4 local_48;
  undefined2 local_44;
  undefined2 local_42;
  undefined2 local_40;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_4;
  
  if (DAT_00563d20 != 0) {
    local_14 = 0;
    local_10 = 0;
    local_c = 0;
    local_44 = 0;
    local_42 = 0;
    local_40 = 0;
    local_4 = 0x3f800000;
    local_48 = 0x24;
    local_58 = 0;
    iVar4 = DAT_00563d20;
    if (*(int *)(DAT_00563d20 + 0x800) != 0) {
      do {
        iVar1 = *(int *)(iVar4 + local_58 * 4);
        if (param_1 == 0) {
          uVar2 = thunk_FUN_00413dd0(iVar1 + 0x20,0);
          uVar3 = thunk_FUN_004136d0(iVar1 + 0x20,0,(DAT_00557d3c >> 3) % uVar2,0,
                                     ((DAT_00557d3c >> 3) + 1) % uVar2,
                                     (float)(DAT_00557d3c & 7) * _DAT_004c76ac,&local_48,0,1);
          *(undefined4 *)(iVar1 + 0xe4) = uVar3;
          iVar4 = DAT_00563d20;
        }
        else if (*(int *)(iVar1 + 0xe4) != 0) {
          thunk_FUN_00413f60(iVar1 + 0x20,0,0xff,2);
          iVar4 = DAT_00563d20;
        }
        local_58 = local_58 + 1;
      } while (local_58 < *(uint *)(iVar4 + 0x800));
    }
  }
  return;
}


