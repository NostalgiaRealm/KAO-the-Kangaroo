/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10006b45 FUN_10006b45
 * Signature and identifiers may be inferred. Body: 10006b45-10006cf1
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10006b45(int param_1)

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
  
  FUN_10004a73(0x19);
  CodePage = FUN_10006cf2(param_1);
  if (CodePage != DAT_1000a8e0) {
    if (CodePage != 0) {
      iVar12 = 0;
      pUVar5 = &DAT_10009e08;
LAB_10006b82:
      if (*pUVar5 != CodePage) goto code_r0x10006b86;
      local_8 = 0;
      puVar15 = &DAT_1000aa00;
      for (iVar10 = 0x40; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      iVar12 = iVar12 * 0x30;
      *(undefined1 *)puVar15 = 0;
      pbVar13 = (byte *)(iVar12 + 0x10009e18);
      do {
        bVar3 = *pbVar13;
        pbVar11 = pbVar13;
        while ((bVar3 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
          uVar8 = (uint)*pbVar11;
          if (uVar8 <= bVar3) {
            bVar4 = (&DAT_10009e00)[local_8];
            do {
              pbVar2 = (byte *)((int)&DAT_1000aa00 + uVar8 + 1);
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
      _DAT_1000a8fc = 1;
      DAT_1000a8e0 = CodePage;
      DAT_1000ab04 = FUN_10006d3c(CodePage);
      DAT_1000a8f0 = *(undefined4 *)(iVar12 + 0x10009e0c);
      DAT_1000a8f4 = *(undefined4 *)(iVar12 + 0x10009e10);
      DAT_1000a8f8 = *(undefined4 *)(iVar12 + 0x10009e14);
      goto LAB_10006cd6;
    }
    goto LAB_10006cd1;
  }
  goto LAB_10006b6c;
code_r0x10006b86:
  pUVar5 = pUVar5 + 0xc;
  iVar12 = iVar12 + 1;
  if (0x10009ef7 < (int)pUVar5) goto code_r0x10006b91;
  goto LAB_10006b82;
code_r0x10006b91:
  BVar6 = GetCPInfo(CodePage,&local_1c);
  uVar8 = 1;
  if (BVar6 == 1) {
    DAT_1000ab04 = 0;
    puVar15 = &DAT_1000aa00;
    for (iVar12 = 0x40; iVar12 != 0; iVar12 = iVar12 + -1) {
      *puVar15 = 0;
      puVar15 = puVar15 + 1;
    }
    *(undefined1 *)puVar15 = 0;
    if (local_1c.MaxCharSize < 2) {
      _DAT_1000a8fc = 0;
      DAT_1000a8e0 = CodePage;
    }
    else {
      DAT_1000a8e0 = CodePage;
      if (local_1c.LeadByte[0] != '\0') {
        pBVar9 = local_1c.LeadByte + 1;
        do {
          bVar3 = *pBVar9;
          if (bVar3 == 0) break;
          for (uVar7 = (uint)pBVar9[-1]; uVar7 <= bVar3; uVar7 = uVar7 + 1) {
            pbVar13 = (byte *)((int)&DAT_1000aa00 + uVar7 + 1);
            *pbVar13 = *pbVar13 | 4;
          }
          pBVar1 = pBVar9 + 1;
          pBVar9 = pBVar9 + 2;
        } while (*pBVar1 != 0);
      }
      do {
        pbVar13 = (byte *)((int)&DAT_1000aa00 + uVar8 + 1);
        *pbVar13 = *pbVar13 | 8;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0xff);
      DAT_1000ab04 = FUN_10006d3c(CodePage);
      _DAT_1000a8fc = 1;
    }
    DAT_1000a8f0 = 0;
    DAT_1000a8f4 = 0;
    DAT_1000a8f8 = 0;
  }
  else {
    if (DAT_1000a764 == 0) {
      uVar14 = 0xffffffff;
      goto LAB_10006ce3;
    }
LAB_10006cd1:
    FUN_10006d6f();
  }
LAB_10006cd6:
  FUN_10006d98();
LAB_10006b6c:
  uVar14 = 0;
LAB_10006ce3:
  FUN_10004ad4(0x19);
  return uVar14;
}

