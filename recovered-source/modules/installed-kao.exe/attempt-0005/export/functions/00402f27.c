/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402f27 thunk_FUN_00452cf0
 * Signature and identifiers may be inferred. Body: 00402f27-00402f2b
 * Decompiler message: 
 */

void thunk_FUN_00452cf0(int *param_1,int *param_2,uint *param_3,uint *param_4,undefined4 param_5)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iStack_120;
  char cStack_11c;
  char cStack_11b;
  char cStack_11a;
  undefined1 uStack_119;
  undefined1 uStack_118;
  ushort uStack_117;
  byte bStack_115;
  ushort uStack_110;
  ushort uStack_10e;
  char cStack_10c;
  byte bStack_10b;
  undefined4 uStack_108;
  int iStack_104;
  undefined1 auStack_100 [256];
  
  uVar2 = thunk_FUN_0049ac00(param_5,1,0x137,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uStack_108 = uVar2;
  thunk_FUN_0049a830(&cStack_11c,0x12,uVar2,0x139,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if (((((cStack_10c != '\b') || (cStack_11b != '\x01')) || (cStack_11a != '\x01')) ||
      ((bStack_115 != 0x18 && (bStack_115 != 0x20)))) ||
     ((0x100 < (uint3)((uint3)uStack_117 + (uint3)CONCAT11(uStack_118,uStack_119)) ||
      ((bStack_10b & 0xc0) != 0)))) {
    thunk_FUN_0042ec60(s_tga8B_Load____s___not_supported_T_004d5154,param_5);
  }
  if (uStack_110 == 0) {
    thunk_FUN_0042ec60(s_tga8B_Load____s___invlid_bitmap_w_004d5124,param_5);
  }
  if (uStack_10e == 0) {
    thunk_FUN_0042ec60(s_tga8B_Load____s___invlid_bitmap_h_004d50f4,param_5);
  }
  *param_3 = (uint)uStack_110;
  *param_4 = (uint)uStack_10e;
  iVar3 = thunk_FUN_0049a380((uint)uStack_10e * (uint)uStack_110,0x158,
                             s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_1 = iVar3;
  iVar4 = thunk_FUN_0049a540(0x400,0x159,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_2 = iVar4;
  if (cStack_11c != '\0') {
    thunk_FUN_0049a830(auStack_100,cStack_11c,uVar2,0x15b,
                       s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  }
  thunk_FUN_0049a830(((int)((uint)CONCAT11(uStack_118,uStack_119) * (uint)bStack_115) >> 3) + iVar4,
                     (int)((CONCAT12(bStack_115,uStack_117) & 0xffff) * (uint)bStack_115) >> 3,uVar2
                     ,0x15c,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a830(iVar3,(uint)uStack_10e * (uint)uStack_110,uVar2,0x15d,
                     s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if (bStack_115 == 0x18) {
    puVar6 = (undefined1 *)(iVar4 + 0x400);
    puVar7 = (undefined1 *)(iVar4 + 0x300);
    if ((undefined1 *)(iVar4 + 0x300) != (undefined1 *)(iVar4 + 0x400)) {
      do {
        puVar8 = puVar7 + -3;
        puVar5 = puVar6 + -4;
        *puVar5 = puVar7[-3];
        puVar6[-3] = puVar7[-2];
        puVar6[-2] = puVar7[-1];
        puVar6[-1] = 0xff;
        puVar6 = puVar5;
        puVar7 = puVar8;
        uVar2 = uStack_108;
      } while (puVar8 != puVar5);
    }
  }
  bStack_10b = bStack_10b & 0x30;
  if (bStack_10b == 0) {
    iStack_120 = 0;
    iVar4 = uStack_10e - 1;
    uVar2 = uStack_108;
    if (0 < iVar4) {
      do {
        iVar11 = 0;
        puVar6 = (undefined1 *)((uint)uStack_110 * iVar4 + iVar3);
        if (uStack_110 != 0) {
          iVar9 = ((uint)uStack_110 * iStack_120 + iVar3) - (int)puVar6;
          do {
            uVar1 = puVar6[iVar9];
            puVar6[iVar9] = *puVar6;
            *puVar6 = uVar1;
            iVar11 = iVar11 + 1;
            puVar6 = puVar6 + 1;
          } while (iVar11 < (int)(uint)uStack_110);
        }
        iStack_120 = iStack_120 + 1;
        iVar4 = iVar4 + -1;
      } while (iStack_120 < iVar4);
    }
  }
  else if (bStack_10b == 0x10) {
    iStack_120 = 0;
    iStack_104 = uStack_10e - 1;
    uVar2 = uStack_108;
    if (0 < iStack_104) {
      do {
        iVar9 = (uint)uStack_110 * iStack_120 + iVar3;
        iVar11 = (uint)uStack_110 * iStack_104 + iVar3;
        iVar4 = 0;
        if (uStack_110 != 0) {
          do {
            iVar10 = iVar4 + 1;
            uVar1 = *(undefined1 *)(((uint)uStack_110 - iVar4) + -1 + iVar9);
            *(undefined1 *)(((uint)uStack_110 - iVar4) + -1 + iVar9) =
                 *(undefined1 *)(iVar4 + iVar11);
            *(undefined1 *)(iVar4 + iVar11) = uVar1;
            iVar4 = iVar10;
          } while (iVar10 < (int)(uint)uStack_110);
        }
        iStack_120 = iStack_120 + 1;
        iStack_104 = iStack_104 + -1;
      } while (iStack_120 < iStack_104);
    }
  }
  else if (((bStack_10b != 0x20) && (bStack_10b == 0x30)) &&
          (iVar4 = 0, uVar2 = uStack_108, uStack_10e != 0)) {
    do {
      iVar9 = (uint)uStack_110 * iVar4 + iVar3;
      iVar11 = 0;
      if (uStack_110 >> 1 != 0) {
        do {
          iVar10 = iVar11 + 1;
          uVar1 = *(undefined1 *)(((uint)uStack_110 - iVar11) + -1 + iVar9);
          *(undefined1 *)(((uint)uStack_110 - iVar11) + -1 + iVar9) =
               *(undefined1 *)(iVar11 + iVar9);
          *(undefined1 *)(iVar11 + iVar9) = uVar1;
          iVar11 = iVar10;
        } while (iVar10 < (int)(uint)(uStack_110 >> 1));
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < (int)(uint)uStack_10e);
  }
  thunk_FUN_0049aa80(uVar2,0x191,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}

