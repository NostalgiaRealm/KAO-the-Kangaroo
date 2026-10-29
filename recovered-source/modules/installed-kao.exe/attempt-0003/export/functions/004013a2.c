/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004013a2 thunk_FUN_00475260
 * Signature and identifiers may be inferred. Body: 004013a2-004013a6
 * Decompiler message: 
 */

void thunk_FUN_00475260(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  undefined4 *puVar6;
  char *_Str2;
  undefined4 *puVar7;
  uint auStack_510 [7];
  undefined1 auStack_4f4 [64];
  undefined4 auStack_4b4 [4];
  undefined4 uStack_4a4;
  undefined4 uStack_4a0;
  undefined1 auStack_49c [4];
  undefined1 auStack_498 [4];
  undefined1 auStack_494 [16];
  undefined4 uStack_484;
  undefined1 auStack_480 [4];
  undefined1 auStack_47c [4];
  undefined1 auStack_478 [4];
  undefined1 auStack_474 [4];
  undefined1 auStack_470 [4];
  undefined1 auStack_46c [32];
  undefined1 auStack_44c [64];
  undefined1 auStack_40c [1024];
  void *pvStack_c;
  code *pcStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  pcStack_8 = reviewed_callback_004c541b;
  pvStack_c = ExceptionList;
  uVar4 = 0;
  DAT_005a95a8 = 0;
  ExceptionList = &pvStack_c;
  FUN_004b364e(auStack_4f4,s_world__s_particle_def_004ddf08,param_1);
  thunk_FUN_004a4870(auStack_4f4,0,1);
  uStack_4 = 0;
  thunk_FUN_004a4b30(auStack_40c,0x400);
  FUN_004b361a(auStack_40c,s_Num____d_004cdd80,auStack_510);
  if (0x13e < auStack_510[0]) {
    thunk_FUN_0042ec60(s_Too_many_emiters_in__s___i_emite_004ddedc,auStack_4f4,auStack_510[0]);
  }
  if (auStack_510[0] != 0) {
    do {
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Class____s_004ddec4,auStack_44c);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Class_from_file__s_read_f_004dde94,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Name____s_004dde7c,
                           &DAT_0057fe00 + DAT_005a95a8 * 0x23);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Name_from_file__s_read_fa_004dde50,auStack_4f4);
      }
      iVar5 = 0;
      iVar1 = DAT_005a95a8 * 0x23;
      if (0 < DAT_005a95a8) {
        _Str2 = (char *)&DAT_0057fe00;
        do {
          iVar2 = __strcmpi((char *)(&DAT_0057fe00 + iVar1),_Str2);
          if (iVar2 == 0) {
            thunk_FUN_0042ec60(s_Duplicated_particle_name__s_in_f_004dde20,
                               &DAT_0057fe00 + DAT_005a95a8 * 0x23,auStack_4f4);
            break;
          }
          iVar5 = iVar5 + 1;
          _Str2 = _Str2 + 0x8c;
        } while (iVar5 < DAT_005a95a8);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Min____f__f__f_004dde04,auStack_4b4 + 3,&uStack_4a4,
                           &uStack_4a0);
      if (iVar1 != 3) {
        thunk_FUN_0042ec60(s_Emiter_Min_from_file__s_read_fai_004dddd4,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Max____f__f__f_004dddb8,auStack_49c,auStack_498,
                           auStack_494);
      if (iVar1 != 3) {
        thunk_FUN_0042ec60(s_Emiter_Max_from_file__s_read_fai_004ddd88,auStack_4f4);
      }
      auStack_4b4[0] = auStack_4b4[3];
      auStack_4b4[1] = uStack_4a4;
      auStack_4b4[2] = uStack_4a0;
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Flags____d_004ddd70,auStack_46c);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Flags_from_file__s_read_f_004ddd40,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Param1____d_004ddd28,auStack_480);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Param1_from_file__s_read_f_004ddcf4,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Param2____d_004ddcdc,auStack_47c);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Param2_from_file__s_read_f_004ddca8,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Param3____d_004ddc90,auStack_478);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Param3_from_file__s_read_f_004ddc5c,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Param4____d_004ddc44,auStack_474);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Param4_from_file__s_read_f_004ddc10,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Color____d_004ddbf8,auStack_470);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Color_from_file__s_read_f_004ddbc8,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar1 = FUN_004b361a(auStack_40c,s_Emiter_Active____d_004ddbb0,
                           &DAT_0057fe78 + DAT_005a95a8 * 0x23);
      if (iVar1 != 1) {
        thunk_FUN_0042ec60(s_Emiter_Active_from_file__s_read_f_004ddb7c,auStack_4f4);
      }
      thunk_FUN_004a4b30(auStack_40c,0x400);
      iVar5 = FUN_004b361a(auStack_40c,s_Emiter_Skill____d_004ddb64,
                           &DAT_0057fe88 + DAT_005a95a8 * 0x23);
      iVar1 = DAT_005a95a8;
      if (iVar5 != 1) {
        (&DAT_0057fe88)[DAT_005a95a8 * 0x23] = 0xf;
      }
      if ((&DAT_0057fe80)[iVar1 * 0x23] == 0x2e) {
        uStack_484 = 0;
      }
      puVar6 = auStack_4b4;
      puVar7 = &DAT_0057fe10 + iVar1 * 0x23;
      for (iVar5 = 0x1a; iVar5 != 0; iVar5 = iVar5 + -1) {
        *puVar7 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
      }
      uVar3 = thunk_FUN_00474ea0(auStack_44c);
      (&DAT_0057fe80)[iVar1 * 0x23] = uVar3;
      (&DAT_0057fe84)[iVar1 * 0x23] = (&DAT_0057fe78)[iVar1 * 0x23];
      DAT_005a95a8 = DAT_005a95a8 + 1;
      uVar4 = uVar4 + 1;
    } while (uVar4 < auStack_510[0]);
  }
  uStack_4 = 0xffffffff;
  thunk_FUN_004a4a00();
  ExceptionList = pvStack_c;
  return;
}

