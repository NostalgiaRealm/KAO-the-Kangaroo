/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402478 thunk_FUN_0040e5f0
 * Signature and identifiers may be inferred. Body: 00402478-0040247c
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0040e5f0(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  uint uVar6;
  short *psVar7;
  uint uStack_8c;
  int iStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  uint uStack_78;
  undefined4 uStack_74;
  uint uStack_70;
  undefined4 uStack_6c;
  undefined1 auStack_68 [104];
  
  DAT_004cd5b8 = -0x73fe9c89;
  iStack_88 = 0;
  if (0 < DAT_00513c30) {
    psVar7 = &DAT_00513c58;
    do {
      thunk_FUN_004a3ca0(0,0);
      thunk_FUN_004a34b0(&uStack_84,0,1,0,iStack_88);
      uVar6 = DAT_004cd5b8 * -0x44bf19b2;
      *(undefined4 *)(psVar7 + -8) = uStack_84;
      uStack_74 = 0;
      *(undefined4 *)(psVar7 + -6) = uStack_80;
      *(undefined4 *)(psVar7 + -4) = uStack_7c;
      psVar7[2] = 0;
      psVar7[3] = 0;
      psVar7[0x22] = 0;
      psVar7[0x23] = 0;
      psVar7[0] = 0;
      psVar7[1] = 0;
      psVar7[-0xffffffff00000002] = 0;
      psVar7[-0xffffffff00000001] = 0;
      psVar7[4] = 0;
      psVar7[5] = 0x3f80;
      psVar7[0x20] = 0;
      psVar7[0x21] = 0;
      *(undefined1 *)(psVar7 + 0x24) = 1;
      *(undefined4 *)(psVar7 + 6) = *(undefined4 *)(psVar7 + 8);
      *(undefined4 *)(psVar7 + 0xc) = *(undefined4 *)(psVar7 + 0x36);
      psVar7[0x108] = 0;
      psVar7[0x109] = 0;
      *(undefined4 *)(psVar7 + 0x12) = *(undefined4 *)(psVar7 + 0x36);
      psVar7[0x10a] = 0;
      psVar7[0x10b] = 0;
      psVar7[0x14] = 0;
      psVar7[0x15] = 0;
      psVar7[0x1a] = 0;
      psVar7[0x1b] = 0;
      uStack_78 = uVar6 >> 0x10;
      psVar7[0x1c] = 0;
      psVar7[0x1d] = 0;
      psVar7[0xe] = 0;
      psVar7[0xf] = 0;
      psVar7[0x1e] = 100;
      psVar7[0x1f] = 0;
      *(undefined4 *)(psVar7 + 0x2e) = *(undefined4 *)(psVar7 + 0x56);
      psVar7[0x30] = 0;
      psVar7[0x31] = 0;
      psVar7[0x32] = 0;
      psVar7[0x33] = 0;
      psVar7[0x34] = 0;
      psVar7[0x35] = 0;
      psVar7[0x82] = 0;
      psVar7[0x83] = 0x42a0;
      iVar3 = __ftol();
      *(int *)(psVar7 + 0x88) = iVar3;
      psVar7[0x8a] = 0;
      psVar7[0x8b] = 0x3f80;
      psVar7[0x94] = 3;
      psVar7[0x95] = 0;
      psVar7[0x96] = 0xff;
      psVar7[0x97] = 0;
      psVar7[0x102] = 1;
      psVar7[0x103] = 0;
      psVar7[0x104] = 2;
      psVar7[0x105] = 0;
      DAT_004cd5b8 = iVar3 + 7 + uVar6;
      psVar7[0x144] = 4;
      psVar7[0x145] = 0;
      psVar7[0x146] = 0;
      psVar7[0x147] = 0;
      psVar7[0x14a] = 0;
      psVar7[0x14b] = 0;
      psVar7[0xe6] = -1;
      psVar7[0xe7] = -1;
      *(int *)(psVar7 + 0x15e) = iStack_88;
      psVar7[0x154] = 0;
      psVar7[0x155] = 0;
      if (*(int *)(psVar7 + 0xa4) == 0) {
        psVar7[0xa6] = -1;
        psVar7[0xa7] = -1;
      }
      else {
        uVar6 = DAT_004cd5b8 * -0x44bf19b2;
        uStack_6c = 0;
        uStack_70 = uVar6 >> 0x10;
        iVar3 = __ftol();
        DAT_004cd5b8 = iVar3 + 7 + uVar6;
        switch(iVar3) {
        case 0:
          uVar1 = 0xff;
          uStack_8c = 0x80;
          uVar2 = 0x80;
          break;
        case 1:
          uVar2 = 0x80;
          uStack_8c = 0xff;
          uVar1 = 0x80;
          break;
        case 2:
          uStack_8c = 0x80;
          uVar1 = 0x80;
          uVar2 = 0xff;
          break;
        case 3:
          uStack_8c = 0xff;
          uVar1 = 0xff;
          uVar2 = 0x80;
          break;
        case 4:
          uVar2 = 0xff;
          uVar1 = 0xff;
          uStack_8c = 0x80;
          break;
        case 5:
          uVar2 = 0xff;
          uStack_8c = 0xff;
          uVar1 = 0x80;
          break;
        default:
          uStack_8c = 0x40;
          uVar2 = 0x80;
          uVar1 = 0xff;
        }
        *(uint *)(psVar7 + 0xa6) = (uint)CONCAT11(uVar1,uVar2) << 8 | uStack_8c;
      }
      if ((DAT_004d2d48 & *(uint *)(psVar7 + 0xfe)) == 0) {
        psVar7[0x94] = 0;
        psVar7[0x95] = 0;
        psVar7[0x96] = 0;
        psVar7[0x97] = 0;
      }
      thunk_FUN_0043bdf0(*(undefined4 *)(psVar7 + -10),*(uint *)(psVar7 + 0xa6) | 0xff000000);
      _DAT_00513bee = (*psVar7 + 0x1000) * 8;
      _DAT_00513bec = psVar7[-2] << 3;
      _DAT_00513c20 = *(undefined4 *)(psVar7 + -6);
      _DAT_00513c1c = *(undefined4 *)(psVar7 + -8);
      _DAT_00513bf0 = psVar7[2] << 3;
      _DAT_00513c24 = *(undefined4 *)(psVar7 + -4);
      _DAT_00513c2c = *(undefined4 *)(psVar7 + 4);
      _DAT_00513be8 = 0x24;
      thunk_FUN_0043bdb0(*(undefined4 *)(psVar7 + -10),&DAT_00513be8);
      if (*(int *)(psVar7 + 0xae) != -1) {
        thunk_FUN_0043cac0(*(undefined4 *)(psVar7 + -10));
      }
      thunk_FUN_0043d170(*(undefined4 *)(psVar7 + -10),1);
      if (*(int *)(psVar7 + 0xfc) == 5) {
        thunk_FUN_0043c590(*(undefined4 *)(psVar7 + -10),4,0x43000000);
      }
      psVar7[0x122] = -1;
      psVar7[0x123] = -1;
      psVar7[0x120] = -1;
      psVar7[0x121] = -1;
      psVar7[0x11e] = -1;
      psVar7[0x11f] = -1;
      psVar7[0x11c] = -1;
      psVar7[0x11d] = -1;
      psVar7[0x11a] = -1;
      psVar7[0x11b] = -1;
      psVar7[0x152] = -1;
      psVar7[0x153] = -1;
      psVar7[0x150] = -1;
      psVar7[0x151] = -1;
      psVar7[0x14e] = -1;
      psVar7[0x14f] = -1;
      psVar7[0x14c] = -1;
      psVar7[0x14d] = -1;
      if (*(int *)(psVar7 + 0xa8) != 0) {
        thunk_FUN_0043d110(*(undefined4 *)(psVar7 + -10),*(undefined4 *)(psVar7 + 0xaa));
        thunk_FUN_0043d140(*(undefined4 *)(psVar7 + -10),*(undefined4 *)(psVar7 + 0xac));
      }
      if (*(int *)(psVar7 + 0xfc) == 3) {
        uVar4 = thunk_FUN_0043b950(s_chmurka_004cdda8,0);
        uStack_84 = 0;
        uStack_80 = 0;
        uStack_7c = 0;
        if (DAT_004cf1b4 == -1) {
          DAT_004cf1b4 = thunk_FUN_0043bac0(uVar4,DAT_00513c30,0,0xffffffff,auStack_68,&uStack_84,
                                            &uStack_84);
        }
        thunk_FUN_0043be50(DAT_004cf1b4,0,0,0,0,0,4);
      }
      iStack_88 = iStack_88 + 1;
      psVar7 = psVar7 + 0x170;
    } while (iStack_88 < DAT_00513c30);
  }
  DAT_0051f444 = 0;
  thunk_FUN_0041d470();
  thunk_FUN_00408570();
  iVar3 = 0;
  if (0 < DAT_00513c30) {
    puVar5 = &DAT_00513c40;
    do {
      thunk_FUN_0040b420(puVar5,iVar3,0);
      iVar3 = iVar3 + 1;
      puVar5 = puVar5 + 0xb8;
    } while (iVar3 < DAT_00513c30);
  }
  thunk_FUN_0049e5c0(s_engine_appear_004cd680,1);
  return;
}

