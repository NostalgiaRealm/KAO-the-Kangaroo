// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00486c60

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00486c60(undefined4 *param_1,undefined4 *param_2)

{
  int iVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  int iStack_808;
  undefined4 auStack_800 [512];
  
  param_1[0x12] = 0;
  *param_1 = *param_2;
  param_1[1] = param_2[1];
  param_1[2] = param_2[2];
  param_1[0xf] = 0x42a00000;
  param_1[0x11] = 0xffffffff;
  if (param_1[0x15] == -1) {
    param_1[0x16] = 1;
    iVar5 = thunk_FUN_00496250(param_2[0x13],DAT_0058cc78);
    param_1[0x15] = iVar5;
    *(undefined4 *)(iVar5 + 0x34) = 0;
    *(undefined1 *)(param_1[0x15] + 0x3e) = 1;
  }
  if (param_1[0x15] == -2) {
    iVar5 = thunk_FUN_00496740(param_2[0x13],DAT_004dc858,DAT_004dc880 * 4,DAT_004dc880 * 4 + 4);
    param_1[0x15] = iVar5;
    *(undefined1 *)(iVar5 + 0x20) = 1;
    *(byte *)(param_1[0x15] + 0x21) = *(byte *)(param_1[0x15] + 0x21) & 0xfe;
    iVar5 = DAT_004dc880 * 4 + 4;
    if (0 < iVar5) {
      puVar6 = auStack_800 + 3;
      do {
        puVar6[-3] = *param_2;
        puVar6[-2] = param_2[1];
        puVar6[-1] = param_2[2];
        *puVar6 = 0;
        iVar5 = iVar5 + -1;
        puVar6 = puVar6 + 4;
      } while (iVar5 != 0);
    }
    iVar5 = 0;
    thunk_FUN_00496940(param_1[0x15],auStack_800);
    if (0 < DAT_004dc880) {
      iStack_808 = 0;
      do {
        cVar3 = __ftol();
        iVar2 = iVar5 * 2;
        cVar3 = -1 - cVar3;
        cVar4 = __ftol();
        cVar4 = -1 - cVar4;
        thunk_FUN_004968c0(param_1[0x15],iStack_808,iVar2,cVar3,0xff,iVar5 * 2 + 2,cVar4,0xff,
                           iVar2 + 1,cVar3,0,1);
        iVar1 = iVar5 + DAT_004dc880;
        thunk_FUN_004968c0(param_1[0x15],(DAT_004dc880 + iVar5) * 2,iVar1 * 2 + 2,cVar3,0xff,
                           iVar1 * 2 + 4,cVar4,0xff,iVar1 * 2 + 3,cVar3,0,1);
        thunk_FUN_004968c0(param_1[0x15],iStack_808 + 1,iVar5 * 2 + 2,cVar4,0xff,iVar2 + 3,cVar4,0,
                           iVar2 + 1,cVar3,0,1);
        iVar1 = iVar5 + DAT_004dc880;
        thunk_FUN_004968c0(param_1[0x15],(DAT_004dc880 + iVar5) * 2 + 1,iVar1 * 2 + 4,cVar4,0xff,
                           iVar1 * 2 + 5,cVar4,0,iVar1 * 2 + 3,cVar3,0,1);
        iVar5 = iVar5 + 1;
        iStack_808 = iStack_808 + 2;
      } while (iVar5 < DAT_004dc880);
    }
  }
  return;
}


