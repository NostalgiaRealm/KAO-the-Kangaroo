/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ecd thunk_FUN_00446f60
 * Signature and identifiers may be inferred. Body: 00402ecd-00402ed1
 * Decompiler message: 
 */

void thunk_FUN_00446f60(byte *param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  uint uVar5;
  uint *puVar6;
  uint *puStack_2c;
  byte abStack_28 [4];
  int iStack_24;
  byte abStack_20 [4];
  int iStack_1c;
  byte abStack_18 [4];
  int iStack_14;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  
  iVar1 = (*DAT_005ccd48)();
  if (iVar1 == 0) {
    thunk_FUN_0042ec60(s_DrawBitmapTC____unable_to_lock_f_004d2bcc);
  }
  (*DAT_005ccd6c)(&iStack_10,abStack_28,&iStack_c,abStack_20,&iStack_8,abStack_18);
  iStack_14 = (*DAT_005ccd60)();
  iStack_4 = 8 - iStack_10;
  iStack_1c = 8 - iStack_8;
  iStack_24 = 8 - iStack_c;
  uVar5 = iStack_14 * param_5 + iVar1;
  puStack_2c = (uint *)((DAT_00632c98 >> 3) * param_4 + uVar5);
  if (DAT_00632c98 == 0x20) {
    if (param_3 != 0) {
      param_4 = param_3;
      do {
        if (param_2 != 0) {
          param_3 = param_2;
          pbVar4 = param_1;
          puVar6 = puStack_2c;
          do {
            param_1 = pbVar4 + 4;
            param_3 = param_3 + -1;
            *puVar6 = (uint)(pbVar4[1] >> ((byte)iStack_24 & 0x1f)) << (abStack_20[0] & 0x1f) |
                      (uint)(pbVar4[2] >> ((byte)iStack_4 & 0x1f)) << (abStack_28[0] & 0x1f) |
                      (uint)(*pbVar4 >> ((byte)iStack_1c & 0x1f)) << (abStack_18[0] & 0x1f);
            pbVar4 = param_1;
            puVar6 = puVar6 + 1;
          } while (param_3 != 0);
        }
        puStack_2c = (uint *)((int)puStack_2c + iStack_14);
        param_4 = param_4 - 1;
      } while (param_4 != 0);
      (*DAT_005ccd4c)();
      return;
    }
  }
  else {
    for (; uVar3 = param_3, puVar6 = puStack_2c, iVar1 = param_2, param_3 != 0;
        param_3 = param_3 - 1) {
      for (; iVar1 != 0; iVar1 = iVar1 + -1) {
        uVar2 = CONCAT22((short)(uVar3 >> 0x10),(ushort)(param_1[1] >> ((byte)iStack_24 & 0x1f))) <<
                (abStack_20[0] & 0x1f);
        uVar3 = CONCAT22((short)(uVar2 >> 0x10),(ushort)(*param_1 >> ((byte)iStack_1c & 0x1f))) <<
                (abStack_18[0] & 0x1f);
        uVar5 = CONCAT22((short)(uVar5 >> 0x10),(ushort)(param_1[2] >> ((byte)iStack_4 & 0x1f))) <<
                (abStack_28[0] & 0x1f) | uVar2 | uVar3;
        *(short *)puVar6 = (short)uVar5;
        param_1 = param_1 + 4;
        puVar6 = (uint *)((int)puVar6 + 2);
      }
      puStack_2c = (uint *)((int)puStack_2c + iStack_14);
    }
  }
  (*DAT_005ccd4c)();
  return;
}

