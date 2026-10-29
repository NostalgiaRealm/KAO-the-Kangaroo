/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401cc1 thunk_FUN_0049d260
 * Signature and identifiers may be inferred. Body: 00401cc1-00401cc5
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0049d260(void)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puStack_118;
  undefined *puStack_104;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 uStack_d8;
  undefined4 uStack_d4;
  undefined4 uStack_d0;
  undefined4 uStack_cc;
  undefined4 uStack_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  uint auStack_b8 [16];
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  uint uStack_6c;
  undefined4 auStack_68 [25];
  undefined4 uStack_4;
  
  auStack_b8[6] = 0xac44;
  auStack_b8[9] = 0xac44;
  uStack_78 = 8;
  uStack_74 = 8;
  uStack_70 = 8;
  puStack_104 = &DAT_005e3418;
  auStack_b8[4] = 0x2b11;
  auStack_b8[5] = 0x5622;
  auStack_b8[7] = 0x2b11;
  auStack_b8[8] = 0x5622;
  uStack_6c = 0x10;
  auStack_68[0] = 0x10;
  auStack_68[1] = 0x10;
  DAT_005e355c = (undefined *)0x1;
  _DAT_005e3420 = 0;
  _DAT_005e3428 = 1;
  _DAT_005e3418 = s_No_sound_004df498;
  FUN_004b1c02();
  puStack_104 = (undefined *)0x1;
  if ((undefined *)0x1 < DAT_005e355c) {
    puVar2 = (uint *)&DAT_005e3438;
    do {
      iVar3 = 0;
      puVar2[1] = 0;
      puStack_118 = (undefined4 *)0x0;
      iVar1 = FUN_004b1bfc(puVar2[-1],&DAT_005e3560);
      if (iVar1 == 0) {
        puStack_118 = (undefined4 *)0x2;
        iVar1 = (**(code **)(*DAT_005e3560 + 0x18))(DAT_005e3560,uStack_4);
        if (iVar1 == 0) {
          puVar4 = auStack_68;
          for (iVar1 = 0x18; iVar1 != 0; iVar1 = iVar1 + -1) {
            *puVar4 = 0;
            puVar4 = puVar4 + 1;
          }
          puStack_118 = auStack_68;
          auStack_68[0] = 0x60;
          iVar1 = (**(code **)(*DAT_005e3560 + 0x10))(DAT_005e3560);
          if (iVar1 != 0) {
            thunk_FUN_0042ec60(s_Couldnt_get_caps_for_DirectSound_004df464);
          }
          *puVar2 = 0;
          if ((uStack_6c & 1) != 0) {
            *puVar2 = 1;
          }
          if ((uStack_6c & 2) != 0) {
            *puVar2 = *puVar2 | 3;
          }
          if ((uStack_6c & 4) != 0) {
            *puVar2 = *puVar2 | 4;
          }
          if ((uStack_6c & 8) != 0) {
            *puVar2 = *puVar2 | 0xc;
          }
          do {
            if ((*puVar2 & 2) == 0) {
              uStack_d8 = 0;
              uStack_d4 = 0;
              uStack_d0 = 0;
              uStack_e0 = 0x14;
              uStack_dc = 0x4001;
              iVar1 = (**(code **)(*DAT_005e3560 + 0xc))(DAT_005e3560,&uStack_e0,&DAT_005ccf90,0);
              if (iVar1 != 0) {
                thunk_FUN_0042ec60(s_Cant_create_primary_sound_buffer_004df108);
              }
              iVar1 = (**(code **)(*DAT_005ccf90 + 0x38))(DAT_005ccf90,&puStack_104);
            }
            else {
              puStack_104 = *(undefined **)((int)auStack_b8 + iVar3);
              uStack_c4 = 0;
              uStack_c0 = 0;
              uStack_bc = 0;
              uStack_cc = 0x14;
              uStack_c8 = 0x4001;
              iVar1 = (**(code **)(*DAT_005e3560 + 0xc))(DAT_005e3560,&uStack_cc,&DAT_005ccf90,0);
              if (iVar1 != 0) {
                thunk_FUN_0042ec60(s_Cant_create_primary_sound_buffer_004df108);
              }
              iVar1 = (**(code **)(*DAT_005ccf90 + 0x38))(DAT_005ccf90,&puStack_118);
            }
            if (iVar1 != 0) {
              thunk_FUN_0042ec60(s__Cant_set_required_sound_buffer_f_004df0d7 + 1);
            }
            *(undefined4 *)((int)auStack_b8 + iVar3 + 0x18) = 1;
            if ((DAT_005e3564 == 0) &&
               (iVar1 = (**(code **)(*DAT_005ccf90 + 8))(DAT_005ccf90), iVar1 != 0)) {
              thunk_FUN_0042ec60(s_Cant_Release_sbuffer___004df1bc);
            }
            iVar3 = iVar3 + 4;
          } while (iVar3 < 0x18);
          if ((auStack_b8[6] != 0) && (auStack_b8[9] != 0)) {
            *puVar2 = *puVar2 | 0x10;
          }
          if ((auStack_b8[7] != 0) && (auStack_b8[10] != 0)) {
            *puVar2 = *puVar2 | 0x20;
          }
          if ((auStack_b8[8] != 0) && (auStack_b8[0xb] != 0)) {
            *puVar2 = *puVar2 | 0x40;
          }
          (**(code **)(*DAT_005e3560 + 8))(DAT_005e3560);
          puVar2[1] = 1;
        }
      }
      puStack_104 = puStack_104 + 1;
      puVar2 = puVar2 + 5;
    } while (puStack_104 < DAT_005e355c);
  }
  return;
}

