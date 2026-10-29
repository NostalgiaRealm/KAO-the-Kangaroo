/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030b7 thunk_FUN_00410c50
 * Signature and identifiers may be inferred. Body: 004030b7-004030bb
 * Decompiler message: 
 */

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */

void thunk_FUN_00410c50(int param_1,int param_2,int param_3)

{
  uint uVar1;
  uint *puVar2;
  float *pfVar3;
  int iVar4;
  int iVar5;
  float *pfVar6;
  int iVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  ushort *puVar10;
  int iStack_1064;
  int iStack_1060;
  undefined1 *puStack_105c;
  int iStack_1058;
  ushort *puStack_1054;
  undefined1 auStack_1050 [16];
  float afStack_1040 [16];
  undefined1 auStack_1000 [4092];
  undefined4 uStack_4;
  
  uStack_4 = 0x410c5a;
  iVar7 = 0;
  iStack_1060 = 0;
  if (0 < *(int *)(param_1 + 0x3c)) {
    iStack_1064 = 0;
    do {
      puVar2 = (uint *)(*(int *)(param_1 + 0x40) + iStack_1064);
      uVar1 = *puVar2;
      puVar8 = (undefined4 *)puVar2[0xb];
      puVar9 = (undefined4 *)(iVar7 * 0x10 + *(int *)(param_1 + 0x10));
      for (iVar4 = (uVar1 & 0xfffffff) << 2; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar9 = *puVar8;
        puVar8 = puVar8 + 1;
        puVar9 = puVar9 + 1;
      }
      iVar7 = iVar7 + uVar1;
      iStack_1060 = iStack_1060 + 1;
      for (iVar4 = 0; iVar4 != 0; iVar4 = iVar4 + -1) {
        *(undefined1 *)puVar9 = *(undefined1 *)puVar8;
        puVar8 = (undefined4 *)((int)puVar8 + 1);
        puVar9 = (undefined4 *)((int)puVar9 + 1);
      }
      iStack_1064 = iStack_1064 + 0x60;
    } while (iStack_1060 < *(int *)(param_1 + 0x3c));
  }
  iStack_1064 = *(int *)(param_1 + 0x10);
  param_3 = param_3 + *(int *)(*(int *)(param_1 + 0x38) + 0x24 + param_2 * 0x28);
  iVar7 = *(int *)(param_1 + 0x3c);
  if (*(int *)(param_1 + 0x44) == 0) {
    iVar4 = 0;
    iStack_1060 = 0;
    puVar2 = (uint *)(*(int *)(param_1 + 0x48) + iVar7 * param_3 * 0xc);
    if (0 < iVar7) {
      puStack_105c = auStack_1000;
      do {
        iVar7 = *(int *)(*(int *)(param_1 + 0x40) + iVar4);
        if (0 < iVar7) {
          thunk_FUN_00410820(auStack_1050,puVar2);
          thunk_FUN_004980a0(afStack_1040,auStack_1050);
          if ((puVar2[1] & 0x2000) != 0) {
            pfVar6 = afStack_1040;
            iStack_1058 = 3;
            do {
              iVar5 = 3;
              pfVar3 = pfVar6;
              do {
                *pfVar3 = -*pfVar3;
                pfVar3 = pfVar3 + 1;
                iVar5 = iVar5 + -1;
              } while (iVar5 != 0);
              pfVar6 = pfVar6 + 4;
              iStack_1058 = iStack_1058 + -1;
            } while (iStack_1058 != 0);
          }
          thunk_FUN_0042cef0(afStack_1040,puVar2);
          thunk_FUN_00494e60(iStack_1064,
                             (((puVar2[2] >> 10 & 7) << 3 | puVar2[1] >> 10 & 7) << 3 |
                             *puVar2 >> 10 & 7) * iVar7 * 0x10 +
                             *(int *)(*(int *)(param_1 + 0x40) + 0x2c + iVar4),afStack_1040,iVar7);
          thunk_FUN_0042cb20(puStack_105c,afStack_1040);
          iStack_1064 = iStack_1064 + iVar7 * 0x10;
        }
        puVar2 = puVar2 + 3;
        iStack_1060 = iStack_1060 + 1;
        iVar4 = iVar4 + 0x60;
        puStack_105c = puStack_105c + 0x40;
      } while (iStack_1060 < *(int *)(param_1 + 0x3c));
    }
  }
  else {
    iVar4 = 0;
    iStack_1060 = 0;
    puVar10 = (ushort *)(*(int *)(param_1 + 0x44) + iVar7 * param_3 * 0x14);
    if (0 < iVar7) {
      puStack_1054 = puVar10 + 4;
      puStack_105c = auStack_1000;
      do {
        iVar7 = *(int *)(*(int *)(param_1 + 0x40) + iVar4);
        if (0 < iVar7) {
          thunk_FUN_00410590(auStack_1050,puVar10);
          thunk_FUN_004980a0(afStack_1040,auStack_1050);
          if ((*puVar10 & 0x8000) != 0) {
            pfVar6 = afStack_1040;
            iStack_1058 = 3;
            do {
              iVar5 = 3;
              pfVar3 = pfVar6;
              do {
                *pfVar3 = -*pfVar3;
                pfVar3 = pfVar3 + 1;
                iVar5 = iVar5 + -1;
              } while (iVar5 != 0);
              pfVar6 = pfVar6 + 4;
              iStack_1058 = iStack_1058 + -1;
            } while (iStack_1058 != 0);
          }
          thunk_FUN_0042cef0(afStack_1040,puStack_1054);
          thunk_FUN_00494e60(iStack_1064,
                             (*puVar10 & 0x7fff) * iVar7 * 0x10 +
                             *(int *)(*(int *)(param_1 + 0x40) + 0x2c + iVar4),afStack_1040,iVar7);
          thunk_FUN_0042cb20(puStack_105c,afStack_1040);
          iStack_1064 = iStack_1064 + iVar7 * 0x10;
        }
        puStack_1054 = puStack_1054 + 10;
        puVar10 = puVar10 + 10;
        iStack_1060 = iStack_1060 + 1;
        iVar4 = iVar4 + 0x60;
        puStack_105c = puStack_105c + 0x40;
      } while (iStack_1060 < *(int *)(param_1 + 0x3c));
      thunk_FUN_00414fb0(param_1);
      return;
    }
  }
  thunk_FUN_00414fb0(param_1);
  return;
}

