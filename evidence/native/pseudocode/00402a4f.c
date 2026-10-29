// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402a4f

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a85d0(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uVar4 = 0;
  if (DAT_00635798 != 0) {
    iVar5 = 0;
    do {
      iVar1 = iVar5 + DAT_00635794;
      iVar2 = *(int *)(iVar5 + 0x1a4 + DAT_00635794);
      if (-1 < iVar2) {
        if ((*(uint *)(iVar1 + 0x34) & 0x40000) == 0) {
          if (*(int *)(iVar1 + 0x1a8) != 0) {
            thunk_FUN_0049e950(*(undefined4 *)(iVar1 + 0x1a0),0);
          }
        }
        else if (((DAT_004d2d48 & *(uint *)(iVar1 + 0x34)) != 0) && (*(int *)(iVar1 + 0x1a8) == 0))
        {
          fStack_c = (*(float *)(iVar1 + 4) + *(float *)(iVar1 + 0x10)) * _DAT_004c714c;
          fStack_8 = (*(float *)(iVar1 + 8) + *(float *)(iVar1 + 0x14)) * _DAT_004c714c;
          fStack_4 = (*(float *)(iVar1 + 0xc) + *(float *)(iVar1 + 0x18)) * _DAT_004c714c;
          uVar3 = thunk_FUN_0049e620(*(undefined4 *)(iVar2 * 0x10 + 0xc + DAT_006357a4),&fStack_c,
                                     *(undefined4 *)(iVar1 + 0x1ac),*(undefined4 *)(iVar1 + 0x1b0),
                                     iVar1 + 0x1a8,0);
          *(undefined4 *)(iVar1 + 0x1a0) = uVar3;
        }
      }
      uVar4 = uVar4 + 1;
      iVar5 = iVar5 + 0x200;
    } while (uVar4 < DAT_00635798);
  }
  return;
}


