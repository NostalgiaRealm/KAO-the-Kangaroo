/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004022a2 thunk_FUN_004528e0
 * Signature and identifiers may be inferred. Body: 004022a2-004022a6
 * Decompiler message: 
 */

void thunk_FUN_004528e0(int *param_1,uint *param_2,uint *param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  int iVar11;
  int iVar12;
  undefined4 *puVar13;
  int iStack_124;
  int iStack_120;
  undefined4 uStack_11c;
  ushort uStack_110;
  ushort uStack_10e;
  char cStack_10c;
  byte bStack_10b;
  undefined4 *puStack_108;
  undefined4 uStack_104;
  undefined1 auStack_100 [256];
  
  uVar1 = thunk_FUN_0049ac00(param_4,1,0xbf,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uStack_104 = uVar1;
  thunk_FUN_0049a830(&uStack_11c,0x12,uVar1,0xc1,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if (cStack_10c == '\x18') {
    if ((bStack_10b & 0xf) == 0) {
LAB_00452942:
      if (((uStack_11c._1_1_ == '\0') && (uStack_11c._2_1_ == '\x02')) && ((bStack_10b & 0xc0) == 0)
         ) goto LAB_00452964;
    }
  }
  else if ((cStack_10c == ' ') && (((bStack_10b & 0xf) == 0 || ((bStack_10b & 0xf) == 8))))
  goto LAB_00452942;
  thunk_FUN_0042ec60(s_tgaTC_Load____s___not_supported_T_004d50c0,param_4);
LAB_00452964:
  if (uStack_110 == 0) {
    thunk_FUN_0042ec60(s_tgaTC_Load____s___invlid_bitmap_w_004d5090,param_4);
  }
  if (uStack_10e == 0) {
    thunk_FUN_0042ec60(s_tgaTC_Load____s___invlid_bitmap_h_004d5060,param_4);
  }
  *param_2 = (uint)uStack_110;
  uVar2 = CONCAT12(cStack_10c,uStack_10e) & 0xffff;
  *param_3 = uVar2;
  iVar3 = thunk_FUN_0049a380(uVar2 * uStack_110 * 4,0xde,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0
                            );
  *param_1 = iVar3;
  if ((char)uStack_11c != '\0') {
    thunk_FUN_0049a830(auStack_100,uStack_11c & 0xff,uVar1,0xe0,
                       s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  }
  iVar4 = (CONCAT12(cStack_10c,uStack_10e) & 0xffff) * (uint)uStack_110 *
          (CONCAT11(bStack_10b,cStack_10c) & 0xff);
  thunk_FUN_0049a830(iVar3,(int)(iVar4 + (iVar4 >> 0x1f & 7U)) >> 3,uVar1,0xe1,
                     s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if (cStack_10c == '\x18') {
    puVar5 = (undefined1 *)(iVar3 + (uint)uStack_10e * (uint)uStack_110 * 3);
    puVar9 = (undefined1 *)(iVar3 + (uint)uStack_10e * (uint)uStack_110 * 4);
    if (puVar5 != puVar9) {
      do {
        puVar6 = puVar5 + -3;
        puVar10 = puVar9 + -4;
        *puVar10 = puVar5[-3];
        puVar9[-3] = puVar5[-2];
        puVar9[-2] = puVar5[-1];
        puVar9[-1] = 0xff;
        puVar5 = puVar6;
        puVar9 = puVar10;
      } while (puVar6 != puVar10);
    }
  }
  bStack_10b = bStack_10b & 0x30;
  if (bStack_10b == 0) {
    iStack_124 = 0;
    iVar4 = uStack_10e - 1;
    if (0 < iVar4) {
      do {
        iVar12 = 0;
        puVar7 = (undefined4 *)(iVar3 + (uint)uStack_110 * iVar4 * 4);
        if (uStack_110 != 0) {
          iVar11 = (iVar3 + (uint)uStack_110 * iStack_124 * 4) - (int)puVar7;
          do {
            uVar1 = *(undefined4 *)(iVar11 + (int)puVar7);
            *(undefined4 *)(iVar11 + (int)puVar7) = *puVar7;
            *puVar7 = uVar1;
            iVar12 = iVar12 + 1;
            puVar7 = puVar7 + 1;
          } while (iVar12 < (int)(uint)uStack_110);
        }
        iStack_124 = iStack_124 + 1;
        iVar4 = iVar4 + -1;
      } while (iStack_124 < iVar4);
    }
  }
  else if (bStack_10b == 0x10) {
    iVar4 = uStack_10e - 1;
    iStack_124 = 0;
    if (0 < iVar4) {
      do {
        iVar12 = iVar3 + (uint)uStack_110 * iStack_124 * 4;
        puStack_108 = (undefined4 *)(iVar3 + (uint)uStack_110 * iVar4 * 4);
        iVar11 = 0;
        puVar7 = puStack_108;
        if (uStack_110 != 0) {
          do {
            iVar8 = (uint)uStack_110 - iVar11;
            iVar11 = iVar11 + 1;
            uVar1 = *(undefined4 *)(iVar12 + -4 + iVar8 * 4);
            *(undefined4 *)(iVar12 + -4 + iVar8 * 4) = *puVar7;
            *puVar7 = uVar1;
            puVar7 = puVar7 + 1;
          } while (iVar11 < (int)(uint)uStack_110);
        }
        iStack_124 = iStack_124 + 1;
        iVar4 = iVar4 + -1;
      } while (iStack_124 < iVar4);
    }
  }
  else if (((bStack_10b != 0x20) && (bStack_10b == 0x30)) && (iStack_120 = 0, uStack_10e != 0)) {
    do {
      iVar4 = 0;
      puVar7 = (undefined4 *)(iVar3 + (uint)uStack_110 * iStack_120 * 4);
      puVar13 = puVar7;
      if (uStack_110 >> 1 != 0) {
        do {
          iVar12 = (uint)uStack_110 - iVar4;
          iVar4 = iVar4 + 1;
          uVar1 = puVar7[iVar12 + -1];
          puVar7[iVar12 + -1] = *puVar13;
          *puVar13 = uVar1;
          puVar13 = puVar13 + 1;
        } while (iVar4 < (int)(uint)(uStack_110 >> 1));
      }
      iStack_120 = iStack_120 + 1;
    } while (iStack_120 < (int)(uint)uStack_10e);
  }
  thunk_FUN_0049aa80(uStack_104,0x127,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}

