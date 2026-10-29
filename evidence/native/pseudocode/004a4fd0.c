// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004a4fd0

/* WARNING: Removing unreachable block (ram,0x004a5204) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_004a4fd0(void)

{
  byte bVar1;
  float fVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  byte *pbVar8;
  undefined **ppuVar9;
  bool bVar10;
  uint local_530;
  int local_52c;
  undefined1 local_50c [256];
  byte local_40c [1024];
  void *local_c;
  undefined1 *puStack_8;
  undefined4 local_4;
  
  puStack_8 = &LAB_004c5466;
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
    iVar3 = thunk_FUN_00473140(local_50c,local_40c);
    if (iVar3 == 0) {
      local_530 = 0;
    }
    else {
      iVar3 = __strcmpi((char *)local_40c,s_undefined_004dfa20);
      if (iVar3 == 0) {
        *(undefined4 *)((int)&DAT_00628be0 + local_52c) = 0;
      }
      else {
        iVar3 = 0;
        ppuVar9 = &PTR_s_undef_004d3d20;
        do {
          pbVar8 = *ppuVar9;
          pbVar4 = local_40c;
          do {
            bVar1 = *pbVar4;
            bVar10 = bVar1 < *pbVar8;
            if (bVar1 != *pbVar8) {
LAB_004a50d5:
              iVar5 = (1 - (uint)bVar10) - (uint)(bVar10 != 0);
              goto LAB_004a50da;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar4[1];
            bVar10 = bVar1 < pbVar8[1];
            if (bVar1 != pbVar8[1]) goto LAB_004a50d5;
            pbVar4 = pbVar4 + 2;
            pbVar8 = pbVar8 + 2;
          } while (bVar1 != 0);
          iVar5 = 0;
LAB_004a50da:
          if (iVar5 == 0) break;
          ppuVar9 = ppuVar9 + 1;
          iVar3 = iVar3 + 1;
        } while ((int)ppuVar9 < 0x4d4170);
        if (iVar3 == 0x114) {
          local_530 = 0;
        }
        else {
          *(int *)((int)&DAT_00628be0 + local_52c) = iVar3;
        }
      }
    }
    local_52c = local_52c + 4;
    if (0x37 < local_52c) {
      uVar6 = thunk_FUN_00472c30(s_Gamma_004dfa18,&DAT_004d2d4c);
      fVar2 = _DAT_004c714c;
      if ((_DAT_004c714c <= DAT_004d2d4c) && (fVar2 = DAT_004d2d4c, _DAT_004c7a84 < DAT_004d2d4c)) {
        fVar2 = _DAT_004c7a84;
      }
      DAT_004d2d4c = fVar2;
      uVar7 = thunk_FUN_00472c30(s_MusicVolume_004dfa08,&DAT_004d5da4);
      fVar2 = _DAT_004c7084;
      if ((_DAT_004c7084 <= DAT_004d5da4) && (fVar2 = DAT_004d5da4, _DAT_004c707c < DAT_004d5da4)) {
        fVar2 = _DAT_004c707c;
      }
      DAT_004d5da4 = fVar2;
      thunk_FUN_00473bd0();
      local_4 = 2;
      thunk_FUN_00473bd0();
      ExceptionList = local_c;
      return local_530 & uVar6 & uVar7;
    }
  } while( true );
}


