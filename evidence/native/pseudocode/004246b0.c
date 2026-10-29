// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004246b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004246b0(float *param_1,undefined1 *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  undefined2 uVar5;
  undefined4 uVar4;
  uint uVar6;
  int iVar7;
  ushort *puVar8;
  undefined1 local_1c [4];
  float local_18;
  float local_10;
  float local_c;
  float local_8;
  float local_4;
  
  if (param_1[1] <= _DAT_004c7084) {
    local_10 = *param_1;
    local_c = param_1[1];
    local_8 = param_1[2];
    local_4 = param_1[3];
  }
  else {
    local_10 = -*param_1;
    local_c = -param_1[1];
    local_8 = -param_1[2];
    local_4 = -param_1[3];
  }
  if (param_2 != (undefined1 *)0x0) {
    *param_2 = 1;
  }
  thunk_FUN_00423640(local_1c,&local_10,DAT_004cf658,&DAT_00523944);
  fVar3 = param_1[4];
  fVar1 = *(float *)((uint)*(ushort *)((int)fVar3 + 0x10) * 0x10 + 4 + (int)param_1[5]);
  uVar6 = (*(byte *)((int)fVar3 + 0x18) & 0x40) >> 6;
  if (1 < uVar6 + 3) {
    puVar8 = (ushort *)((int)fVar3 + 0x12);
    iVar7 = uVar6 + 2;
    do {
      fVar2 = *(float *)((uint)*puVar8 * 0x10 + 4 + (int)param_1[5]);
      fVar3 = (float)((uint)CONCAT21((short)((uint)*puVar8 * 0x10 >> 0x10),fVar2 < fVar1) << 8);
      if (fVar2 < fVar1) {
        fVar1 = fVar2;
      }
      puVar8 = puVar8 + 1;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
  }
  uVar5 = (undefined2)((uint)fVar3 >> 0x10);
  if (local_18 <= fVar1) {
    local_18 = fVar1;
  }
  fVar1 = DAT_00523948 + _DAT_004cf65c + _DAT_004c7278;
  uVar4 = CONCAT22(uVar5,(ushort)(local_18 < fVar1) << 8 |
                         (ushort)(NAN(local_18) || NAN(fVar1)) << 10 |
                         (ushort)(local_18 == fVar1) << 0xe);
  if (local_18 < fVar1) {
    fVar1 = fVar1 - local_18;
    *param_3 = fVar1;
    uVar4 = CONCAT22(uVar5,(ushort)(fVar1 < _DAT_004c71dc) << 8 |
                           (ushort)(NAN(fVar1) || NAN(_DAT_004c71dc)) << 10 |
                           (ushort)(fVar1 == _DAT_004c71dc) << 0xe);
    if (fVar1 < _DAT_004c71dc) {
      return CONCAT31((int3)((uint)uVar4 >> 8),1);
    }
  }
  *param_3 = 0.0;
  return uVar4;
}


