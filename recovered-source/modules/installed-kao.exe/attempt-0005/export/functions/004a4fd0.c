/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a4fd0 FUN_004a4fd0
 * Signature and identifiers may be inferred. Body: 004a4fd0-004a5248
 * Decompiler message: 
 */

/* WARNING: Removing unreachable block (ram,0x004a5204) */

uint FUN_004a4fd0(void)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  byte *pbVar7;
  undefined **ppuVar8;
  bool bVar9;
  uint local_530;
  int local_52c;
  undefined1 local_50c [256];
  byte local_40c [1024];
  void *local_c;
  code *pcStack_8;
  undefined4 local_4;
  
  pcStack_8 = reviewed_callback_004c5466;
  local_c = ExceptionList;
  DAT_004d2d4c = 1.0;
  DAT_004d5da4 = 1.0;
  local_4 = 1;
  local_530 = 1;
  ExceptionList = &local_c;
  thunk_FUN_004737d0(s_kao_set_004dfa34,1,0,1,0);
  local_52c = 0;
  do {
    FUN_004b364e(local_50c,s_Key_s_004dfa2c,*(undefined4 *)((int)&PTR_DAT_004df95c + local_52c));
    iVar2 = thunk_FUN_00473140(local_50c,local_40c);
    if (iVar2 == 0) {
      local_530 = 0;
    }
    else {
      iVar2 = __strcmpi((char *)local_40c,s_undefined_004dfa20);
      if (iVar2 == 0) {
        *(undefined4 *)((int)&DAT_00628be0 + local_52c) = 0;
      }
      else {
        iVar2 = 0;
        ppuVar8 = &PTR_s_undef_004d3d20;
        do {
          pbVar7 = *ppuVar8;
          pbVar3 = local_40c;
          do {
            bVar1 = *pbVar3;
            bVar9 = bVar1 < *pbVar7;
            if (bVar1 != *pbVar7) {
LAB_004a50d5:
              iVar4 = (1 - (uint)bVar9) - (uint)(bVar9 != 0);
              goto LAB_004a50da;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar3[1];
            bVar9 = bVar1 < pbVar7[1];
            if (bVar1 != pbVar7[1]) goto LAB_004a50d5;
            pbVar3 = pbVar3 + 2;
            pbVar7 = pbVar7 + 2;
          } while (bVar1 != 0);
          iVar4 = 0;
LAB_004a50da:
          if (iVar4 == 0) break;
          ppuVar8 = ppuVar8 + 1;
          iVar2 = iVar2 + 1;
        } while ((int)ppuVar8 < 0x4d4170);
        if (iVar2 == 0x114) {
          local_530 = 0;
        }
        else {
          *(int *)((int)&DAT_00628be0 + local_52c) = iVar2;
        }
      }
    }
    local_52c = local_52c + 4;
    if (0x37 < local_52c) {
      uVar5 = thunk_FUN_00472c30(s_Gamma_004dfa18,&DAT_004d2d4c);
      if (0.5 <= DAT_004d2d4c) {
        if (3.0 < DAT_004d2d4c) {
          DAT_004d2d4c = 3.0;
        }
      }
      else {
        DAT_004d2d4c = 0.5;
      }
      uVar6 = thunk_FUN_00472c30(s_MusicVolume_004dfa08,&DAT_004d5da4);
      if (0.0 <= DAT_004d5da4) {
        if (1.0 < DAT_004d5da4) {
          DAT_004d5da4 = 1.0;
        }
      }
      else {
        DAT_004d5da4 = 0.0;
      }
      thunk_FUN_00473bd0();
      local_4 = 2;
      thunk_FUN_00473bd0();
      ExceptionList = local_c;
      return local_530 & uVar5 & uVar6;
    }
  } while( true );
}

