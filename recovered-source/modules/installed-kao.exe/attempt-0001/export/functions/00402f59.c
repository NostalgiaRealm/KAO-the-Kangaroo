/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f59 thunk_FUN_004485b0
 * Signature and identifiers may be inferred. Body: 00402f59-00402f5d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004485b0(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  bool bVar8;
  float10 fVar9;
  longlong lVar10;
  
  iVar4 = thunk_FUN_0041bef0();
  iVar4 = DAT_00557d3c - iVar4;
  if (DAT_00557d44 == 0) {
LAB_004485f8:
    DAT_005581d8 = 0;
  }
  else {
    iVar5 = thunk_FUN_0045c520();
    if ((((iVar5 != 0) || (DAT_0055ace8 != 0)) || (0xba < iVar4)) || (DAT_005581d8 = 1, iVar4 < 4))
    goto LAB_004485f8;
  }
  if (DAT_005581dc == 2) {
    DAT_005581e0 = DAT_005581e0 + 1;
    if (0x167 < DAT_005581e0) {
      DAT_005581e0 = 0x168;
      DAT_005581dc = 3;
    }
  }
  else if (DAT_005581dc != 3) {
    DAT_005581e0 = 0;
  }
  thunk_FUN_0045a440();
  uVar1 = rdtsc();
  uVar7 = DAT_00557d3c & 3;
  if (0 < DAT_005581ac) {
    DAT_005581ac = DAT_005581ac + -1;
  }
  if (0 < DAT_005581b0) {
    DAT_005581b0 = DAT_005581b0 + -1;
  }
  if (DAT_005581a4 != 0) {
    thunk_FUN_00434600();
  }
  DAT_004d2d54 = 0;
  thunk_FUN_00494c00();
  if (uVar7 == 0) {
    thunk_FUN_00477610();
  }
  else {
    thunk_FUN_00478f30();
  }
  if (DAT_005581d8 == 0) {
    thunk_FUN_004aac30(uVar7);
    thunk_FUN_004ab200(uVar7);
    if (uVar7 == 0) {
      thunk_FUN_00443080();
    }
  }
  thunk_FUN_004aab00(uVar7);
  thunk_FUN_004ab130(uVar7);
  if (DAT_004daacc != 0) {
    thunk_FUN_0046a7b0();
  }
  uVar2 = rdtsc();
  if (DAT_004cf680 != 0) {
    thunk_FUN_00426eb0(uVar7);
  }
  uVar3 = rdtsc();
  uVar6 = (uint)uVar3 - (uint)uVar2;
  iVar4 = ((int)((ulonglong)uVar3 >> 0x20) - (int)((ulonglong)uVar2 >> 0x20)) -
          (uint)((uint)uVar3 < (uint)uVar2);
  if (DAT_005581d8 != 0) goto LAB_004488c5;
  thunk_FUN_004a46a0();
  if (((DAT_00558194 != 0) || (DAT_0055b07c == 0)) || (DAT_00557d38 != 0)) goto LAB_004488c5;
  if (DAT_00565c64 < 0x1f5) {
LAB_00448776:
    if ((0x15e < DAT_00565c64) && (DAT_00565c64 < 0x168)) {
      if (DAT_0056600c < 1) {
        iVar5 = thunk_FUN_00457b50();
        bVar8 = iVar5 == 0;
      }
      else {
        bVar8 = DAT_0055a924 == '\0';
      }
      if (bVar8) {
        DAT_005581f0 = 1;
        if (DAT_0056600c == 0) {
          thunk_FUN_00457b10(500,1);
          thunk_FUN_00453db0(0xffffffff);
          thunk_FUN_00453fb0(500);
        }
        else {
          thunk_FUN_00453db0(0xffffffff);
          thunk_FUN_00453fb0(500);
        }
      }
    }
  }
  else {
    if (DAT_0056600c < 1) {
      iVar5 = thunk_FUN_00457b50();
      bVar8 = iVar5 == 0;
    }
    else {
      bVar8 = DAT_0055a924 == '\0';
    }
    if (!bVar8) goto LAB_00448776;
    DAT_00557d38 = 7;
  }
  if ((DAT_00557d44 | 1) != 0) {
    if (500 < DAT_00578d84) {
      if (DAT_0056600c < 1) {
        iVar5 = thunk_FUN_00457b50();
        bVar8 = iVar5 == 0;
      }
      else {
        bVar8 = DAT_0055a924 == '\0';
      }
      if (bVar8) {
        DAT_00557d38 = 7;
        goto LAB_004488c5;
      }
    }
    if ((0x7d < DAT_00578d84) && (DAT_00578d84 < 0x87)) {
      if (DAT_0056600c < 1) {
        iVar5 = thunk_FUN_00457b50();
        bVar8 = iVar5 == 0;
      }
      else {
        bVar8 = DAT_0055a924 == '\0';
      }
      if (bVar8) {
        DAT_005581f0 = 1;
        if (DAT_0056600c == 0) {
          thunk_FUN_00457b10(500,1);
          thunk_FUN_00453db0(0xffffffff);
          thunk_FUN_00453fb0(500);
        }
        else {
          thunk_FUN_00453db0(0xff000000);
          thunk_FUN_00453fb0(0x7d);
        }
      }
    }
  }
LAB_004488c5:
  thunk_FUN_00429330();
  if (uVar7 == 0) {
    _DAT_005efba8 = _DAT_005efba8 + 0.07;
  }
  if (DAT_005581d8 == 0) {
    thunk_FUN_0040c800(uVar7);
    thunk_FUN_0043cb50(uVar7);
  }
  if (uVar7 == 0) {
    thunk_FUN_00419840();
  }
  if (DAT_005581a4 != 0) {
    thunk_FUN_004347c0();
  }
  uVar2 = rdtsc();
  uVar7 = (uint)uVar2 - (uint)uVar1;
  iVar5 = ((int)((ulonglong)uVar2 >> 0x20) - (int)((ulonglong)uVar1 >> 0x20)) -
          (uint)((uint)uVar2 < (uint)uVar1);
  bVar8 = CARRY4(DAT_00557d60,uVar7);
  DAT_00557d60 = DAT_00557d60 + uVar7;
  DAT_00557d64 = DAT_00557d64 + iVar5 + (uint)bVar8;
  bVar8 = CARRY4(DAT_00557d68,uVar6);
  DAT_00557d68 = DAT_00557d68 + uVar6;
  DAT_00557d6c = DAT_00557d6c + iVar4 + (uint)bVar8;
  bVar8 = CARRY4(DAT_00557d50,uVar7);
  DAT_00557d50 = DAT_00557d50 + uVar7;
  DAT_00557d54 = DAT_00557d54 + iVar5 + (uint)bVar8;
  bVar8 = CARRY4(DAT_00557d58,uVar6);
  DAT_00557d58 = DAT_00557d58 + uVar6;
  DAT_00557d5c = DAT_00557d5c + iVar4 + (uint)bVar8;
  bVar8 = 0xfffffffe < DAT_00557d70;
  DAT_00557d70 = DAT_00557d70 + 1;
  DAT_00557d74 = DAT_00557d74 + (uint)bVar8;
  lVar10 = __allrem(DAT_00557d70,DAT_00557d74,0x7d,0);
  if (lVar10 == 0) {
    fVar9 = (float10)CONCAT44(DAT_00557d5c,DAT_00557d58);
    DAT_00557d58 = 0;
    DAT_00557d5c = 0;
    lVar10 = CONCAT44(DAT_00557d54,DAT_00557d50);
    DAT_00557d50 = 0;
    DAT_00557d54 = 0;
    _DAT_00557d48 = (float)((fVar9 * (float10)100.0) / (float10)lVar10);
    lVar10 = CONCAT44(DAT_00557d84,DAT_00557d80);
    DAT_00557d80 = 0;
    DAT_00557d84 = 0;
    _DAT_00557d88 = (float)(((float10)lVar10 * (float10)100.0) / fVar9);
    lVar10 = CONCAT44(DAT_00557d7c,DAT_00557d78);
    DAT_00557d78 = 0;
    DAT_00557d7c = 0;
    _DAT_00557d8c = (float)(((float10)lVar10 * (float10)100.0) / fVar9);
  }
  _DAT_00557d4c =
       (float)(((float10)CONCAT44(DAT_00557d6c,DAT_00557d68) * (float10)100.0) /
              (float10)CONCAT44(DAT_00557d64,DAT_00557d60));
  return;
}

