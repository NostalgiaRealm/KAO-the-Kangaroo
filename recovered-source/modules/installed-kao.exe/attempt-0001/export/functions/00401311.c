/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401311 thunk_FUN_00453150
 * Signature and identifiers may be inferred. Body: 00401311-00401315
 * Decompiler message: 
 */

void thunk_FUN_00453150(undefined4 *param_1,undefined4 *param_2,uint *param_3,int *param_4,
                       undefined4 param_5)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  byte *pbVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  byte *pbVar12;
  uint uVar13;
  int iVar14;
  uint uStack_9c;
  char cStack_80;
  char cStack_7f;
  char cStack_7e;
  char cStack_7d;
  short sStack_7c;
  short sStack_7a;
  ushort uStack_78;
  ushort uStack_76;
  
  uVar3 = thunk_FUN_0049ac00(param_5,1,0x1a9,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uVar4 = thunk_FUN_0049b0f0(uVar3,0x1aa,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  thunk_FUN_0049a830(&cStack_80,0x80,uVar3,0x1ab,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  if ((((cStack_80 != '\n') || (cStack_7f != '\x05')) || (sStack_7c != 0)) ||
     (((sStack_7a != 0 || (cStack_7e != '\x01')) || ((cStack_7d != '\b' || (uVar4 < 0x381)))))) {
    thunk_FUN_0042ec60(s_pcx8B_Load____s___not_supported_P_004d51a4,param_5);
  }
  pbVar5 = (byte *)thunk_FUN_0049a8d0(uVar4 - 0x80,uVar3,0x1b5,
                                      s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  uVar11 = uStack_78 + 1;
  iVar14 = uStack_76 + 1;
  *param_3 = uVar11;
  *param_4 = iVar14;
  pbVar6 = (byte *)thunk_FUN_0049a380(0x400,0x1b8,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_2 = pbVar6;
  pbVar7 = (byte *)thunk_FUN_0049a380(iVar14 * uVar11,0x1b9,
                                      s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  *param_1 = pbVar7;
  thunk_FUN_0049aa80(uVar3,0x1ba,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  iVar9 = 0x100;
  pbVar8 = pbVar5 + (uVar4 - 0x380);
  do {
    *pbVar6 = pbVar8[2];
    pbVar6[1] = pbVar8[1];
    pbVar6[2] = *pbVar8;
    pbVar6[3] = 0xff;
    pbVar6 = pbVar6 + 4;
    iVar9 = iVar9 + -1;
    pbVar8 = pbVar8 + 3;
    pbVar12 = pbVar5;
  } while (iVar9 != 0);
  for (; iVar14 != 0; iVar14 = iVar14 + -1) {
    uStack_9c = 0;
    pbVar8 = pbVar7;
    pbVar6 = pbVar12;
    if (uVar11 != 0) {
      do {
        bVar1 = *pbVar6;
        pbVar12 = pbVar6 + 1;
        if ((bVar1 & 0xc0) == 0xc0) {
          bVar2 = *pbVar12;
          pbVar12 = pbVar6 + 2;
          pbVar7 = pbVar8;
          if ((bVar1 & 0x3f) != 0) {
            uVar13 = (byte)((bVar1 & 0x3f) - 1) + 1;
            pbVar7 = pbVar8 + uVar13;
            for (uVar10 = uVar13 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
              *(uint *)pbVar8 = CONCAT22(CONCAT11(bVar2,bVar2),CONCAT11(bVar2,bVar2));
              pbVar8 = pbVar8 + 4;
            }
            for (uVar10 = uVar13 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
              *pbVar8 = bVar2;
              pbVar8 = pbVar8 + 1;
            }
            uStack_9c = uStack_9c + uVar13;
          }
        }
        else {
          *pbVar8 = bVar1;
          pbVar7 = pbVar8 + 1;
          uStack_9c = uStack_9c + 1;
        }
        pbVar8 = pbVar7;
        pbVar6 = pbVar12;
      } while (uStack_9c < uVar11);
    }
  }
  if (uVar4 < (uint)((int)pbVar12 - (int)pbVar5)) {
    thunk_FUN_0042ec60(s_Error_in_pcx_file___s___004d5188,param_5);
  }
  thunk_FUN_0049a740(pbVar5,0x1da,s_C__Tate_Tatuator_denis_asrc_load_004d4fa0);
  return;
}

