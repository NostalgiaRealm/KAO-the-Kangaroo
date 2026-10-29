/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401681 thunk_FUN_004a8310
 * Signature and identifiers may be inferred. Body: 00401681-00401685
 * Decompiler message: 
 */

void thunk_FUN_004a8310(void)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint uStack_4;
  
  uStack_4 = 0;
  if (DAT_00635798 != 0) {
    puVar1 = DAT_00635794 + 0x4a;
    puVar2 = DAT_00635794;
    do {
      puVar1[-2] = 0;
      puVar1[-1] = 0;
      *puVar1 = 0;
      puVar1[1] = 0x3f800000;
      puVar1[2] = 0x3f800000;
      puVar1[3] = 0x3f800000;
      uVar3 = puVar1[-0x3d];
      puVar1[0x24] = 1;
      puVar1[0x23] = 1;
      puVar1[0x25] = 0;
      puVar1[-0x32] = ~uVar3 >> 6 & 1;
      puVar1[-0x31] = 0;
      puVar1[-6] = 0;
      puVar1[-10] = 0;
      puVar1[-9] = 0;
      puVar1[-0x2f] = 0xffffffff;
      puVar1[-0x30] = 0;
      puVar1[-0x29] = 0;
      puVar1[-0x28] = 0;
      puVar1[-0x27] = 0;
      puVar1[-8] = (-(uint)(puVar1[-0x43] != 1) & 0x100) - 1;
      puVar1[-0x3f] = 0xffffffff;
      puVar1[-0x40] = 0xffffffff;
      puVar1[-0x3e] = 0;
      *puVar2 = 0;
      puVar1[-7] = 1;
      if ((uVar3 & 0x20) != 0) {
        *puVar2 = 1;
      }
      if ((puVar1[-0x3d] & 0x1000) != 0) {
        *puVar2 = *puVar2 | 2;
      }
      if ((puVar1[-0x3d] & 0x4000) != 0) {
        *puVar2 = *puVar2 | 4;
      }
      if ((puVar1[-0x3d] & 0x2000) != 0) {
        *puVar2 = *puVar2 | 0x10;
      }
      if ((puVar1[-0x3d] & 0x800000) != 0) {
        *puVar2 = *puVar2 | 0x10;
      }
      if ((DAT_004d2d48 & puVar1[-0x3d]) == 0) {
        *puVar2 = *puVar2 | 0x20;
      }
      puVar1 = puVar1 + 0x80;
      *puVar2 = *puVar2 & 0xfffffff7;
      uStack_4 = uStack_4 + 1;
      puVar2 = puVar2 + 0x80;
    } while (uStack_4 < DAT_00635798);
  }
  uVar3 = 0;
  iVar4 = DAT_00635754;
  if (DAT_00635750 != 0) {
    do {
      thunk_FUN_0042cad0(iVar4 + 0xb8);
      if ((*(uint *)(iVar4 + 0x34) & 0x2000) != 0) {
        thunk_FUN_0042bc90(*(undefined4 *)(iVar4 + 0x19c),iVar4);
        *(undefined4 *)(iVar4 + 0x10c) = 0;
      }
      if (*(int *)(iVar4 + 400) != 0) {
        thunk_FUN_0045ac80(*(int *)(iVar4 + 400),0);
      }
      *(undefined4 *)(iVar4 + 0x178) = *(undefined4 *)(iVar4 + 0x138);
      *(undefined4 *)(iVar4 + 0x17c) = *(undefined4 *)(iVar4 + 0x13c);
      *(undefined4 *)(iVar4 + 0x180) = *(undefined4 *)(iVar4 + 0x140);
      *(undefined4 *)(iVar4 + 0x144) = 6;
      *(undefined4 *)(iVar4 + 0x148) = *(undefined4 *)(iVar4 + 0x194);
      *(undefined2 *)(iVar4 + 0x14c) = *(undefined2 *)(iVar4 + 0x198);
      uVar3 = uVar3 + 1;
      *(uint *)(iVar4 + 0x34) = *(uint *)(iVar4 + 0x34) & 0x7fffffff;
      iVar4 = iVar4 + 0x200;
    } while (uVar3 < DAT_00635750);
  }
  return;
}

