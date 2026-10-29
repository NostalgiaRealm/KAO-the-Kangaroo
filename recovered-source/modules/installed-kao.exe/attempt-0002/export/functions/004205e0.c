/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004205e0 FUN_004205e0
 * Signature and identifiers may be inferred. Body: 004205e0-00420760
 * Decompiler message: 
 */

void FUN_004205e0(int param_1)

{
  float *pfVar1;
  int iVar2;
  int iVar3;
  float *pfVar4;
  int iVar5;
  float10 fVar6;
  undefined4 local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_14 [5];
  
  iVar2 = param_1;
  if (*(int *)(param_1 + 0x34) == *(int *)(param_1 + 0x38) + -1) {
    local_24 = 0.0;
    local_20 = 0.0;
    local_1c = 192.0;
    thunk_FUN_00466840(&local_24,&local_24,
                       CONCAT22((short)((uint)*(int *)(param_1 + 0x34) >> 0x10),
                                *(short *)(param_1 + 0x18) + 0x1000) << 3);
    pfVar1 = (float *)(iVar2 + 8);
    iVar5 = 0;
    *pfVar1 = local_24 + *(float *)(iVar2 + 8);
    *(float *)(iVar2 + 0xc) = local_20 + *(float *)(iVar2 + 0xc);
    *(float *)(iVar2 + 0x10) = local_1c + *(float *)(iVar2 + 0x10);
    do {
      thunk_FUN_004a3ca0(0,0);
      fVar6 = (float10)thunk_FUN_004a3ed0(pfVar1,*(undefined4 *)((int)&DAT_00523880 + iVar5));
      *(float *)((int)local_14 + iVar5) = (float)fVar6;
      iVar5 = iVar5 + 4;
    } while (iVar5 < 0x14);
    iVar5 = 1;
    iVar3 = 2;
    pfVar4 = local_14;
    do {
      pfVar4 = pfVar4 + 1;
      if (*pfVar4 < local_14[0]) {
        local_14[0] = *pfVar4;
        iVar5 = iVar3;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 6);
    thunk_FUN_004a3e30(DAT_0052387c,(&DAT_0052387c)[iVar5]);
    thunk_FUN_004a3ed0(pfVar1,DAT_0052387c);
    thunk_FUN_004a3cd0(&param_1,&local_28);
    *(int *)(iVar2 + 0x7c) = param_1;
    *(undefined4 *)(iVar2 + 0x80) = local_28;
    thunk_FUN_004083b0(iVar2,0,0);
    *(undefined1 *)(iVar2 + 0x60) = 1;
    *(undefined4 *)(iVar2 + 0x58) = 900;
    DAT_0052386c = 0x3f800000;
    *(byte *)(DAT_00523898 + 0x6d) = *(byte *)(DAT_00523898 + 0x6d) | 1;
    *(undefined4 *)(iVar2 + 0x2dc) = 0x42b40000;
    if ((DAT_004d2d48 != 1) && (DAT_004d2d48 != 2)) {
      if (DAT_004d2d48 != 4) {
        *(undefined4 *)(iVar2 + 0x118) = 100;
        return;
      }
      *(undefined4 *)(iVar2 + 0x118) = 0x19;
      return;
    }
    *(undefined4 *)(iVar2 + 0x118) = 0x14;
  }
  return;
}

