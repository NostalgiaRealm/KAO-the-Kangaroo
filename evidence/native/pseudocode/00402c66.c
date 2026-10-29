// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402c66

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a7e80(void)

{
  float *pfVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  int iVar8;
  int iVar9;
  int iStack_28;
  uint uStack_24;
  uint uStack_20;
  int iStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  float fStack_4;
  
  uStack_20 = 0;
  if (DAT_00635798 != 0) {
    iStack_1c = 0;
    do {
      iVar6 = iStack_1c + DAT_00635794;
      (**(code **)(iVar6 + 0x20))(iVar6,1);
      thunk_FUN_004a7cf0(iVar6);
      *(undefined4 *)(iVar6 + 0x1bc) = 0;
      uStack_24 = 0;
      if (*(int *)(iVar6 + 0x58) != 0) {
        iStack_28 = 0;
        do {
          iVar5 = iStack_28 + *(int *)(iVar6 + 0x4c);
          pfVar1 = (float *)((uint)*(ushort *)(iVar5 + 0x10) * 0x10 + *(int *)(iVar6 + 0x38));
          fStack_c = *pfVar1;
          uVar4 = (*(byte *)(iVar5 + 0x18) & 0x40) >> 6;
          fStack_8 = pfVar1[1];
          fStack_4 = pfVar1[2];
          fStack_18 = *pfVar1;
          fStack_14 = pfVar1[1];
          fStack_10 = pfVar1[2];
          if (uVar4 != 0xfffffffe && uVar4 != 0xfffffffd) {
            puVar7 = (ushort *)(iVar5 + 0x12);
            iVar9 = uVar4 + 2;
            do {
              pfVar1 = (float *)((uint)*puVar7 * 0x10 + *(int *)(iVar6 + 0x38));
              if (*pfVar1 <= fStack_c) {
                fStack_c = *pfVar1;
              }
              if (pfVar1[1] <= fStack_8) {
                fStack_8 = pfVar1[1];
              }
              if (pfVar1[2] <= fStack_4) {
                fStack_4 = pfVar1[2];
              }
              if (fStack_18 <= *pfVar1) {
                fStack_18 = *pfVar1;
              }
              if (fStack_14 <= pfVar1[1]) {
                fStack_14 = pfVar1[1];
              }
              if (fStack_10 <= pfVar1[2]) {
                fStack_10 = pfVar1[2];
              }
              puVar7 = puVar7 + 1;
              iVar9 = iVar9 + -1;
            } while (iVar9 != 0);
          }
          if ((float)_DAT_004c7020 <= *(float *)(iVar6 + 0x10) - *(float *)(iVar6 + 4)) {
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar8 = 0;
            }
            else {
              iVar8 = 10;
              if (iVar9 < 0xb) {
                iVar8 = iVar9;
              }
            }
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar9 = 0;
            }
            else if (10 < iVar9) {
              iVar9 = 10;
            }
            uVar4 = (1 << ((char)iVar9 + 1U & 0x1f)) - 1U ^ (1 << ((byte)iVar8 & 0x1f)) - 1U;
          }
          else {
            uVar4 = 0x7ff;
          }
          uVar4 = (*(uint *)(iVar5 + 0x1c) ^ uVar4) & 0x7ff ^ *(uint *)(iVar5 + 0x1c);
          *(uint *)(iVar5 + 0x1c) = uVar4;
          if ((float)_DAT_004c7020 <= *(float *)(iVar6 + 0x14) - *(float *)(iVar6 + 8)) {
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar8 = 0;
            }
            else {
              iVar8 = 9;
              if (iVar9 < 10) {
                iVar8 = iVar9;
              }
            }
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar9 = 0;
            }
            else if (9 < iVar9) {
              iVar9 = 9;
            }
            uVar2 = (1 << ((char)iVar9 + 1U & 0x1f)) - 1U ^ (1 << ((byte)iVar8 & 0x1f)) - 1U;
          }
          else {
            uVar2 = 0x3ff;
          }
          uVar2 = (uVar2 & 0x3ff) << 0xb;
          *(uint *)(iVar5 + 0x1c) = uVar2 | uVar4 & 0xffe007ff;
          if ((float)_DAT_004c7020 <= *(float *)(iVar6 + 0x18) - *(float *)(iVar6 + 0xc)) {
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar8 = 0;
            }
            else {
              iVar8 = 10;
              if (iVar9 < 0xb) {
                iVar8 = iVar9;
              }
            }
            iVar9 = __ftol();
            if (iVar9 < 0) {
              iVar9 = 0;
            }
            else if (10 < iVar9) {
              iVar9 = 10;
            }
            uVar3 = (1 << ((char)iVar9 + 1U & 0x1f)) - 1U ^ (1 << ((byte)iVar8 & 0x1f)) - 1U;
          }
          else {
            uVar3 = 0x7ff;
          }
          *(uint *)(iVar5 + 0x1c) = uVar2 | uVar4 & 0x7ff | uVar3 << 0x15;
          uStack_24 = uStack_24 + 1;
          iStack_28 = iStack_28 + 0x20;
        } while (uStack_24 < *(uint *)(iVar6 + 0x58));
      }
      uStack_20 = uStack_20 + 1;
      iStack_1c = iStack_1c + 0x200;
    } while (uStack_20 < DAT_00635798);
  }
  return;
}


