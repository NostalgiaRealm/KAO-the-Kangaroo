// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0047d430

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047d430(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined2 extraout_var;
  int iVar4;
  undefined2 extraout_var_00;
  uint uVar5;
  
  puVar1 = param_2;
  if ((param_2[0x12] & 0xff) == 1) {
    param_2[6] = DAT_00578d24;
    param_2[7] = DAT_00578d28;
    param_2[8] = DAT_00578d2c;
    param_2[7] = (float)param_2[7] + _DAT_004c7118;
  }
  if ((param_2[0x12] & 0xff) == 2) {
    param_2[6] = *param_2;
    param_2[7] = param_2[1];
    param_2[8] = param_2[2];
  }
  *(undefined4 *)(param_1 + 0x48) = 0;
  *(uint *)(param_1 + 0x44) = param_2[0x11] & 0xffffff | 0x64000000;
  if (param_2[0x11] == 0xffffff) {
    param_2[0x11] = &DAT_00646eff;
    *(undefined4 *)(param_1 + 0x44) = 0x64646eff;
  }
  if (*(int *)(param_1 + 0x54) == -1) {
    iVar2 = thunk_FUN_00496740(param_2[0x13],DAT_0058cc1c,param_2[0xd] * 4,param_2[0xd] * 4 + 4);
    *(int *)(param_1 + 0x54) = iVar2;
    *(undefined1 *)(iVar2 + 0x20) = 1;
    *(byte *)(*(int *)(param_1 + 0x54) + 0x21) = *(byte *)(*(int *)(param_1 + 0x54) + 0x21) & 0xfe;
    uVar5 = 0;
    puVar3 = *(undefined4 **)(*(int *)(param_1 + 0x54) + 0x18);
    if ((param_2[0xd] & 0x3fffffff) != 0x3fffffff) {
      do {
        uVar5 = uVar5 + 1;
        *puVar3 = param_2[3];
        puVar3[1] = param_2[4];
        puVar3[2] = param_2[5];
        puVar3[3] = *(undefined4 *)(param_1 + 0x44);
        puVar3 = puVar3 + 4;
      } while (uVar5 < param_2[0xd] * 4 + 4U);
    }
    uVar5 = 0;
    if (param_2[0xd] != 0) {
      param_2 = (undefined4 *)0x0;
      do {
        iVar2 = uVar5 * 2;
        thunk_FUN_004968c0(*(undefined4 *)(param_1 + 0x54),param_2,iVar2,0,0,uVar5 * 2 + 2,0xff,0,
                           iVar2 + 1,0,0xff,1);
        iVar4 = CONCAT22(extraout_var,*(short *)(puVar1 + 0xd) + (short)uVar5);
        thunk_FUN_004968c0(*(undefined4 *)(param_1 + 0x54),(puVar1[0xd] + uVar5) * 2,iVar4 * 2 + 2,0
                           ,0,iVar4 * 2 + 4,0xff,0,iVar4 * 2 + 3,0,0xff,1);
        thunk_FUN_004968c0(*(undefined4 *)(param_1 + 0x54),(int)param_2 + 1,uVar5 * 2 + 2,0xff,0,
                           iVar2 + 3,0xff,0xff,iVar2 + 1,0,0xff,1);
        iVar2 = CONCAT22(extraout_var_00,*(short *)(puVar1 + 0xd) + (short)uVar5);
        thunk_FUN_004968c0(*(undefined4 *)(param_1 + 0x54),(puVar1[0xd] + uVar5) * 2 + 1,
                           iVar2 * 2 + 4,0xff,0,iVar2 * 2 + 5,0xff,0xff,iVar2 * 2 + 3,0,0xff,1);
        uVar5 = uVar5 + 1;
        param_2 = (undefined4 *)((int)param_2 + 2);
      } while (uVar5 < (uint)puVar1[0xd]);
    }
  }
  return;
}


