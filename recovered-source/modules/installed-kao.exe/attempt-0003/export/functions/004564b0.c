/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004564b0 FUN_004564b0
 * Signature and identifiers may be inferred. Body: 004564b0-0045680c
 * Decompiler message: 
 */

void FUN_004564b0(undefined4 param_1,undefined4 param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  uint *puVar6;
  int local_458;
  uint local_454;
  uint local_450 [8];
  uint local_430;
  uint uStack_42c;
  uint uStack_428;
  uint uStack_424;
  uint uStack_420;
  undefined2 uStack_41c;
  undefined2 uStack_41a;
  undefined2 uStack_418;
  uint local_414;
  uint local_410;
  uint local_40c;
  uint local_408;
  uint local_404;
  undefined1 auStack_400 [1024];
  
  local_454 = 0;
  if (DAT_00635750 != 0) {
    local_458 = 0;
    do {
      puVar1 = (uint *)(local_458 + DAT_00635754);
      puVar1[7] = 3;
      thunk_FUN_0049a830(local_450,0x50,param_1,0x336,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar5 = local_450;
      puVar6 = puVar1 + 0x26;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *puVar5;
        puVar5 = puVar5 + 1;
        puVar6 = puVar6 + 1;
      }
      puVar1[0x20] = local_410;
      if (DAT_0063577c < local_430) {
        thunk_FUN_0042ec60(s__s__max_mesh_id_out_of_range__004d5c14,param_2);
      }
      iVar4 = DAT_00635778;
      puVar1[0xd] = local_414;
      puVar5 = (uint *)(iVar4 + local_430 * 0x104);
      puVar1[0xd] = local_414 | 0x100000;
      puVar1[0x69] = local_40c;
      puVar1[0x6b] = local_408;
      puVar1[0x6c] = local_404;
      puVar1[99] = (uint)puVar5;
      uVar2 = puVar5[1];
      puVar1[0x15] = 0;
      puVar1[0x14] = uVar2;
      puVar1[0x16] = uVar2;
      puVar1[0x11] = *puVar5;
      uVar2 = thunk_FUN_0049a450(puVar5[0x30],puVar5[1] << 5,0x34b,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar1[0x13] = uVar2;
      puVar1[0x72] = puVar5[0x40];
      puVar1[0x73] = puVar5[0x3a];
      puVar1[0x74] = puVar5[0x3b];
      puVar1[0x75] = puVar5[0x3c];
      puVar1[0x76] = puVar5[0x3d];
      puVar1[0x77] = puVar5[0x3e];
      puVar1[0x78] = puVar5[0x3f];
      uVar2 = thunk_FUN_0049a380(puVar1[0x11] << 4,0x352,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                                );
      puVar1[0xe] = uVar2;
      uVar2 = thunk_FUN_0049a380(puVar1[0x16] * 0x60,0x353,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar1[0xf] = uVar2;
      puVar1[0x12] = puVar1[0x16] * 3;
      uVar2 = *puVar5;
      uVar3 = thunk_FUN_0049a8d0(uVar2 << 2,param_1,0x35c,
                                 s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar1[0x46] = uVar3;
      uVar2 = thunk_FUN_0049a450(uVar3,uVar2 << 2,0x35d,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814)
      ;
      puVar1[0x47] = uVar2;
      puVar1[0x51] = 6;
      *(undefined2 *)(puVar1 + 0x52) = uStack_41c;
      *(undefined2 *)((int)puVar1 + 0x14a) = uStack_41a;
      *(undefined2 *)(puVar1 + 0x53) = uStack_418;
      puVar1[0x5e] = uStack_42c;
      puVar1[0x5f] = uStack_428;
      puVar1[0x60] = uStack_424;
      puVar1[0x62] = uStack_420;
      puVar1[0x18] = 1;
      *puVar1 = *puVar1 & 0xfffffffe;
      puVar1[0x43] = 0;
      thunk_FUN_0042dc50(puVar1 + 0x2e,puVar1 + 0x51);
      puVar1[0x4e] = puVar1[0x5e];
      puVar1[0x4f] = puVar1[0x5f];
      puVar1[0x50] = puVar1[0x60];
      puVar1[0x65] = puVar1[0x52];
      *(short *)(puVar1 + 0x66) = (short)puVar1[0x53];
      uVar2 = thunk_FUN_00413e00(puVar5);
      puVar1[0x3e] = uVar2;
      if ((puVar1[0xd] & 0x2000) != 0) {
        uVar2 = thunk_FUN_0049a380(0x4c0,0x37b,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        puVar1[0x67] = uVar2;
        FUN_004b364e(auStack_400,s_objects__s_control_def_004d5bf8,puVar5 + 0x31);
        thunk_FUN_0042a950(puVar1[0x67],puVar1,auStack_400,puVar5);
      }
      if (puVar5[0x39] == 0) {
        puVar1[100] = 0;
      }
      else {
        uVar2 = thunk_FUN_0049a380(0x24,0x381,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        puVar1[100] = uVar2;
        thunk_FUN_0045abb0(uVar2,puVar5[0x39]);
        thunk_FUN_0045b020(puVar1[100],0x43b40000,0x44960000);
      }
      local_454 = local_454 + 1;
      local_458 = local_458 + 0x200;
    } while (local_454 < DAT_00635750);
  }
  return;
}

