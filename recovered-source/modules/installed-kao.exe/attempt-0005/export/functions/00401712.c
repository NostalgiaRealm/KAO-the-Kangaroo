/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401712 thunk_FUN_004471e0
 * Signature and identifiers may be inferred. Body: 00401712-00401716
 * Decompiler message: 
 */

void thunk_FUN_004471e0(byte *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                       int param_7,int param_8)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  byte *pbVar7;
  uint uVar8;
  uint uVar9;
  byte bVar10;
  uint uVar11;
  uint *puVar12;
  uint *puVar13;
  int iStack_440;
  int iStack_43c;
  uint *puStack_438;
  uint uStack_434;
  byte abStack_428 [4];
  byte abStack_424 [4];
  byte abStack_420 [4];
  int iStack_41c;
  int iStack_418;
  int iStack_414;
  int iStack_410;
  int iStack_40c;
  int iStack_408;
  int iStack_404;
  uint auStack_400 [256];
  
  iVar5 = (*DAT_005ccd48)();
  if (iVar5 == 0) {
    thunk_FUN_0042ec60(s_DrawBitmap__unable_to_lock_frame_004d2c00);
  }
  iVar6 = (*DAT_005ccd60)();
  (*DAT_005ccd6c)(&iStack_410,abStack_424,&iStack_404,abStack_420,&iStack_40c,abStack_428);
  iStack_414 = 8 - iStack_404;
  iStack_408 = 8 - iStack_410;
  uVar11 = 8 - iStack_40c;
  iStack_41c = iVar6 * param_8;
  puStack_438 = (uint *)(iVar6 * param_6 + iVar5 + (DAT_00632c98 >> 3) * param_5);
  bVar10 = (byte)iStack_408;
  iStack_43c._0_1_ = (byte)uVar11;
  bVar1 = (byte)iStack_43c;
  if (param_2 == 0) {
    uVar11 = (param_3 * 0x3fffffff + param_7) * 4;
    if (DAT_00632c98 == 0x20) {
      if (param_4 != 0) {
        uStack_434 = param_4;
        do {
          if (param_3 != 0) {
            iStack_418 = param_3;
            pbVar7 = param_1;
            puVar12 = puStack_438;
            do {
              param_1 = pbVar7 + 4;
              iStack_418 = iStack_418 + -1;
              *puVar12 = (uint)(pbVar7[1] >> ((byte)iStack_414 & 0x1f)) << (abStack_420[0] & 0x1f) |
                         (uint)(pbVar7[2] >> (bVar10 & 0x1f)) << (abStack_424[0] & 0x1f) |
                         (uint)(*pbVar7 >> ((byte)iStack_43c & 0x1f)) << (abStack_428[0] & 0x1f);
              pbVar7 = param_1;
              puVar12 = puVar12 + 1;
            } while (iStack_418 != 0);
            iStack_418 = 0;
          }
          puStack_438 = (uint *)((int)puStack_438 + iStack_41c);
          param_1 = param_1 + uVar11;
          uStack_434 = uStack_434 + -1;
        } while (uStack_434 != 0);
        (*DAT_005ccd4c)();
        return;
      }
    }
    else if (DAT_00632c98 == 0x18) {
      if (param_4 != 0) {
        iStack_418 = param_4;
        do {
          if (param_3 != 0) {
            uStack_434 = param_3 + 1U >> 1;
            pbVar7 = param_1;
            puVar12 = puStack_438 + 1;
            do {
              param_1 = pbVar7 + 8;
              uVar9 = (uint)(pbVar7[1] >> ((byte)iStack_414 & 0x1f)) << (abStack_420[0] & 0x1f) |
                      (uint)(pbVar7[2] >> (bVar10 & 0x1f)) << (abStack_424[0] & 0x1f) |
                      (uint)(*pbVar7 >> ((byte)iStack_43c & 0x1f)) << (abStack_428[0] & 0x1f);
              bVar1 = pbVar7[5];
              bVar2 = pbVar7[6];
              bVar3 = pbVar7[4];
              *(short *)(puVar12 + -1) = (short)uVar9;
              uVar8 = (uint)(bVar1 >> ((byte)iStack_414 & 0x1f)) << (abStack_420[0] & 0x1f) |
                      (uint)(bVar2 >> (bVar10 & 0x1f)) << (abStack_424[0] & 0x1f) |
                      (uint)(bVar3 >> ((byte)iStack_43c & 0x1f)) << (abStack_428[0] & 0x1f);
              *(ushort *)((int)puVar12 + -2) = (ushort)(uVar9 >> 0x10) | (ushort)(byte)uVar8 << 8;
              *(short *)puVar12 = (short)(uVar8 >> 8);
              uStack_434 = uStack_434 - 1;
              pbVar7 = param_1;
              puVar12 = (uint *)((int)puVar12 + 6);
            } while (uStack_434 != 0);
          }
          param_1 = param_1 + uVar11;
          puStack_438 = (uint *)((int)puStack_438 + iStack_41c);
          iStack_418 = iStack_418 + -1;
        } while (iStack_418 != 0);
        (*DAT_005ccd4c)();
        return;
      }
    }
    else if (param_4 != 0) {
      uStack_434 = param_4;
      uVar9 = uVar11;
      puVar12 = puStack_438;
      iVar5 = param_3;
      puVar13 = puStack_438;
      do {
        for (; iVar5 != 0; iVar5 = iVar5 + -1) {
          uVar8 = CONCAT22((short)(uVar9 >> 0x10),(ushort)(param_1[1] >> ((byte)iStack_414 & 0x1f)))
                  << (abStack_420[0] & 0x1f);
          uVar9 = CONCAT22((short)(uVar8 >> 0x10),(ushort)(*param_1 >> ((byte)iStack_43c & 0x1f)))
                  << (abStack_428[0] & 0x1f);
          puVar12 = (uint *)(CONCAT22((short)((uint)puVar12 >> 0x10),
                                      (ushort)(param_1[2] >> (bVar10 & 0x1f))) <<
                             (abStack_424[0] & 0x1f) | uVar8 | uVar9);
          *(short *)puStack_438 = (short)puVar12;
          param_1 = param_1 + 4;
          puStack_438 = (uint *)((int)puStack_438 + 2);
        }
        puStack_438 = (uint *)((int)puVar13 + iStack_41c);
        param_1 = param_1 + uVar11;
        uStack_434 = uStack_434 + -1;
        uVar9 = uVar11;
        puVar12 = puStack_438;
        iVar5 = param_3;
        puVar13 = puStack_438;
      } while (uStack_434 != 0);
    }
  }
  else {
    param_7 = param_7 - param_3;
    if (DAT_00632c98 == 0x20) {
      iStack_43c = 0x100;
      pbVar7 = (byte *)(param_2 + 1);
      puVar12 = auStack_400;
      do {
        iStack_43c = iStack_43c + -1;
        *puVar12 = (uint)(pbVar7[-1] >> (bVar1 & 0x1f)) << (abStack_428[0] & 0x1f) |
                   (uint)(pbVar7[1] >> (bVar10 & 0x1f)) << (abStack_424[0] & 0x1f) |
                   (uint)(*pbVar7 >> ((byte)iStack_414 & 0x1f)) << (abStack_420[0] & 0x1f);
        pbVar7 = pbVar7 + 4;
        puVar12 = puVar12 + 1;
      } while (iStack_43c != 0);
      uVar4 = 0x20;
      iVar5 = param_3;
      puVar12 = puStack_438;
      if (param_4 != 0) {
        do {
          for (; DAT_00632c98 = uVar4, iVar5 != 0; iVar5 = iVar5 + -1) {
            bVar1 = *param_1;
            param_1 = param_1 + 1;
            *puStack_438 = auStack_400[bVar1];
            puStack_438 = puStack_438 + 1;
            uVar4 = DAT_00632c98;
          }
          puStack_438 = (uint *)((int)puVar12 + iStack_41c);
          param_1 = param_1 + param_7;
          param_4 = param_4 + -1;
          uVar4 = DAT_00632c98;
          iVar5 = param_3;
          puVar12 = puStack_438;
        } while (param_4 != 0);
        (*DAT_005ccd4c)();
        return;
      }
    }
    else if (DAT_00632c98 == 0x18) {
      iStack_43c = 0x100;
      pbVar7 = (byte *)(param_2 + 1);
      puVar12 = auStack_400;
      do {
        iStack_43c = iStack_43c + -1;
        *puVar12 = (uint)(pbVar7[-1] >> (bVar1 & 0x1f)) << (abStack_428[0] & 0x1f) |
                   (uint)(pbVar7[1] >> (bVar10 & 0x1f)) << (abStack_424[0] & 0x1f) |
                   (uint)(*pbVar7 >> ((byte)iStack_414 & 0x1f)) << (abStack_420[0] & 0x1f);
        pbVar7 = pbVar7 + 4;
        puVar12 = puVar12 + 1;
      } while (iStack_43c != 0);
      if (param_4 != 0) {
        do {
          if (param_3 != 0) {
            puVar12 = puStack_438 + 1;
            uVar11 = param_3 + 1U >> 1;
            do {
              uVar9 = auStack_400[*param_1];
              uVar8 = auStack_400[param_1[1]];
              *(short *)(puVar12 + -1) = (short)uVar9;
              param_1 = param_1 + 2;
              *(ushort *)((int)puVar12 + -2) = (ushort)(uVar9 >> 0x10) | (ushort)(byte)uVar8 << 8;
              *(short *)puVar12 = (short)(uVar8 >> 8);
              puVar12 = (uint *)((int)puVar12 + 6);
              uVar11 = uVar11 - 1;
            } while (uVar11 != 0);
          }
          puStack_438 = (uint *)((int)puStack_438 + iStack_41c);
          param_1 = param_1 + param_7;
          param_4 = param_4 + -1;
        } while (param_4 != 0);
        (*DAT_005ccd4c)();
        return;
      }
    }
    else {
      iStack_440 = 0x100;
      pbVar7 = (byte *)(param_2 + 1);
      uVar9 = DAT_00632c98;
      puVar12 = auStack_400;
      do {
        uVar8 = CONCAT22((short)(uVar9 >> 0x10),(ushort)(pbVar7[-1] >> ((byte)iStack_43c & 0x1f)))
                << (abStack_428[0] & 0x1f);
        uVar9 = CONCAT22((short)(uVar8 >> 0x10),(ushort)(*pbVar7 >> ((byte)iStack_414 & 0x1f))) <<
                (abStack_420[0] & 0x1f);
        uVar11 = CONCAT22((short)(uVar11 >> 0x10),(ushort)(pbVar7[1] >> (bVar10 & 0x1f))) <<
                 (abStack_424[0] & 0x1f) | uVar8 | uVar9;
        iStack_440 = iStack_440 + -1;
        *(short *)puVar12 = (short)uVar11;
        pbVar7 = pbVar7 + 4;
        puVar12 = (uint *)((int)puVar12 + 2);
      } while (iStack_440 != 0);
      iVar5 = param_3;
      puVar12 = puStack_438;
      if (param_4 != 0) {
        do {
          for (; iVar5 != 0; iVar5 = iVar5 + -1) {
            bVar1 = *param_1;
            param_1 = param_1 + 1;
            *(undefined2 *)puStack_438 = *(undefined2 *)((int)auStack_400 + (uint)bVar1 * 2);
            puStack_438 = (uint *)((int)puStack_438 + 2);
          }
          puStack_438 = (uint *)((int)puVar12 + iStack_41c);
          param_1 = param_1 + param_7;
          param_4 = param_4 + -1;
          iVar5 = param_3;
          puVar12 = puStack_438;
        } while (param_4 != 0);
        (*DAT_005ccd4c)();
        return;
      }
    }
  }
  (*DAT_005ccd4c)();
  return;
}

