/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10004030 FUN_10004030
 * Signature and identifiers may be inferred. Body: 10004030-100041dc
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10004030(int param_1)

{
  BYTE *pBVar1;
  byte *pbVar2;
  byte bVar3;
  byte bVar4;
  UINT CodePage;
  UINT *pUVar5;
  BOOL BVar6;
  uint uVar7;
  uint uVar8;
  BYTE *pBVar9;
  int iVar10;
  byte *pbVar11;
  int iVar12;
  byte *pbVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  _cpinfo local_1c;
  uint local_8;
  
  FUN_10002126(0x19);
  CodePage = FUN_100041dd(param_1);
  if (CodePage != DAT_100081d0) {
    if (CodePage != 0) {
      iVar12 = 0;
      pUVar5 = &DAT_10007768;
LAB_1000406d:
      if (*pUVar5 != CodePage) goto code_r0x10004071;
      local_8 = 0;
      puVar15 = &DAT_10008300;
      for (iVar10 = 0x40; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      iVar12 = iVar12 * 0x30;
      *(undefined1 *)puVar15 = 0;
      pbVar13 = (byte *)(iVar12 + 0x10007778);
      do {
        bVar3 = *pbVar13;
        pbVar11 = pbVar13;
        while ((bVar3 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
          uVar8 = (uint)*pbVar11;
          if (uVar8 <= bVar3) {
            bVar4 = (&DAT_10007760)[local_8];
            do {
              pbVar2 = (byte *)((int)&DAT_10008300 + uVar8 + 1);
              *pbVar2 = *pbVar2 | bVar4;
              uVar8 = uVar8 + 1;
            } while (uVar8 <= bVar3);
          }
          pbVar11 = pbVar11 + 2;
          bVar3 = *pbVar11;
        }
        local_8 = local_8 + 1;
        pbVar13 = pbVar13 + 8;
      } while (local_8 < 4);
      _DAT_100081ec = 1;
      DAT_100081d0 = CodePage;
      DAT_10008404 = FUN_10004227(CodePage);
      DAT_100081e0 = *(undefined4 *)(iVar12 + 0x1000776c);
      DAT_100081e4 = *(undefined4 *)(iVar12 + 0x10007770);
      DAT_100081e8 = *(undefined4 *)(iVar12 + 0x10007774);
      goto LAB_100041c1;
    }
    goto LAB_100041bc;
  }
  goto LAB_10004057;
code_r0x10004071:
  pUVar5 = pUVar5 + 0xc;
  iVar12 = iVar12 + 1;
  if (0x10007857 < (int)pUVar5) goto code_r0x1000407c;
  goto LAB_1000406d;
code_r0x1000407c:
  BVar6 = GetCPInfo(CodePage,&local_1c);
  uVar8 = 1;
  if (BVar6 == 1) {
    DAT_10008404 = 0;
    puVar15 = &DAT_10008300;
    for (iVar12 = 0x40; iVar12 != 0; iVar12 = iVar12 + -1) {
      *puVar15 = 0;
      puVar15 = puVar15 + 1;
    }
    *(undefined1 *)puVar15 = 0;
    if (local_1c.MaxCharSize < 2) {
      _DAT_100081ec = 0;
      DAT_100081d0 = CodePage;
    }
    else {
      DAT_100081d0 = CodePage;
      if (local_1c.LeadByte[0] != '\0') {
        pBVar9 = local_1c.LeadByte + 1;
        do {
          bVar3 = *pBVar9;
          if (bVar3 == 0) break;
          for (uVar7 = (uint)pBVar9[-1]; uVar7 <= bVar3; uVar7 = uVar7 + 1) {
            pbVar13 = (byte *)((int)&DAT_10008300 + uVar7 + 1);
            *pbVar13 = *pbVar13 | 4;
          }
          pBVar1 = pBVar9 + 1;
          pBVar9 = pBVar9 + 2;
        } while (*pBVar1 != 0);
      }
      do {
        pbVar13 = (byte *)((int)&DAT_10008300 + uVar8 + 1);
        *pbVar13 = *pbVar13 | 8;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0xff);
      DAT_10008404 = FUN_10004227(CodePage);
      _DAT_100081ec = 1;
    }
    DAT_100081e0 = 0;
    DAT_100081e4 = 0;
    DAT_100081e8 = 0;
  }
  else {
    if (DAT_10008044 == 0) {
      uVar14 = 0xffffffff;
      goto LAB_100041ce;
    }
LAB_100041bc:
    FUN_1000425a();
  }
LAB_100041c1:
  FUN_10004283();
LAB_10004057:
  uVar14 = 0;
LAB_100041ce:
  FUN_10002187(0x19);
  return uVar14;
}

