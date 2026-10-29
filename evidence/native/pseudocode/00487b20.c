// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00487b20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00487b20(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 uVar6;
  int iStack_ec;
  uint uStack_e4;
  undefined4 auStack_e0 [56];
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[0xf] = 0x42a00000;
  param_1[0x11] = 0xffffffff;
  if (param_1[0x15] == -2) {
    iVar3 = thunk_FUN_00496740(param_2[0x13],DAT_0058cc7c,DAT_004dc884 * 2,DAT_004dc884 * 2 + 2);
    param_1[0x15] = iVar3;
    *(undefined1 *)(iVar3 + 0x20) = 2;
    *(byte *)(param_1[0x15] + 0x21) = *(byte *)(param_1[0x15] + 0x21) & 0xfe;
    iVar3 = 0xe;
    puVar4 = auStack_e0 + 3;
    do {
      iVar3 = iVar3 + -1;
      puVar4[-3] = *param_2;
      uVar6 = param_2[1];
      puVar4[-2] = uVar6;
      puVar4[-1] = param_2[2];
      *puVar4 = 0;
      puVar4 = puVar4 + 4;
    } while (iVar3 != 0);
    thunk_FUN_00496940(param_1[0x15],auStack_e0);
    iVar3 = 0;
    if (0 < DAT_004dc884) {
      iStack_ec = 0;
      do {
        uVar2 = __ftol();
        uVar6 = CONCAT31((int3)((uint)uVar6 >> 8),uVar2);
        iVar1 = iVar3 * 2;
        uVar5 = __ftol();
        uStack_e4 = uVar5 & 0xff;
        thunk_FUN_004968c0(param_1[0x15],iStack_ec,iVar1,uVar6,0xff,iVar3 * 2 + 2,uVar5,0xff,
                           iVar1 + 1,uVar6,0,0);
        thunk_FUN_004968c0(param_1[0x15],iStack_ec + 1,iVar3 * 2 + 2,uStack_e4,0xff,iVar1 + 3,
                           uStack_e4,0,iVar1 + 1,uVar6,0,0);
        iVar3 = iVar3 + 1;
        iStack_ec = iStack_ec + 2;
      } while (iVar3 < DAT_004dc884);
    }
  }
  return;
}


