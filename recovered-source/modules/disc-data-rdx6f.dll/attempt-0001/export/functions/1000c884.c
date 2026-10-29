/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000c884 FUN_1000c884
 * Signature and identifiers may be inferred. Body: 1000c884-1000ca30
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000c884(int param_1)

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
  
  FUN_10009f7d(0x19);
  CodePage = FUN_1000ca31(param_1);
  if (CodePage != DAT_100deefc) {
    if (CodePage != 0) {
      iVar12 = 0;
      pUVar5 = &DAT_10020ff0;
LAB_1000c8c1:
      if (*pUVar5 != CodePage) goto code_r0x1000c8c5;
      local_8 = 0;
      puVar15 = &DAT_100df0a0;
      for (iVar10 = 0x40; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar15 = 0;
        puVar15 = puVar15 + 1;
      }
      iVar12 = iVar12 * 0x30;
      *(undefined1 *)puVar15 = 0;
      pbVar13 = (byte *)(iVar12 + 0x10021000);
      do {
        bVar3 = *pbVar13;
        pbVar11 = pbVar13;
        while ((bVar3 != 0 && (bVar3 = pbVar11[1], bVar3 != 0))) {
          uVar8 = (uint)*pbVar11;
          if (uVar8 <= bVar3) {
            bVar4 = (&DAT_10020fe8)[local_8];
            do {
              pbVar2 = (byte *)((int)&DAT_100df0a0 + uVar8 + 1);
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
      DAT_100def8c = 1;
      DAT_100deefc = CodePage;
      DAT_100df1a4 = FUN_1000ca7b(CodePage);
      DAT_100def80 = *(undefined4 *)(iVar12 + 0x10020ff4);
      DAT_100def84 = *(undefined4 *)(iVar12 + 0x10020ff8);
      DAT_100def88 = *(undefined4 *)(iVar12 + 0x10020ffc);
      goto LAB_1000ca15;
    }
    goto LAB_1000ca10;
  }
  goto LAB_1000c8ab;
code_r0x1000c8c5:
  pUVar5 = pUVar5 + 0xc;
  iVar12 = iVar12 + 1;
  if ((UINT *)0x100210df < pUVar5) goto code_r0x1000c8d0;
  goto LAB_1000c8c1;
code_r0x1000c8d0:
  BVar6 = GetCPInfo(CodePage,&local_1c);
  uVar8 = 1;
  if (BVar6 == 1) {
    DAT_100df1a4 = 0;
    puVar15 = &DAT_100df0a0;
    for (iVar12 = 0x40; iVar12 != 0; iVar12 = iVar12 + -1) {
      *puVar15 = 0;
      puVar15 = puVar15 + 1;
    }
    *(undefined1 *)puVar15 = 0;
    if (local_1c.MaxCharSize < 2) {
      DAT_100def8c = 0;
      DAT_100deefc = CodePage;
    }
    else {
      DAT_100deefc = CodePage;
      if (local_1c.LeadByte[0] != '\0') {
        pBVar9 = local_1c.LeadByte + 1;
        do {
          bVar3 = *pBVar9;
          if (bVar3 == 0) break;
          for (uVar7 = (uint)pBVar9[-1]; uVar7 <= bVar3; uVar7 = uVar7 + 1) {
            pbVar13 = (byte *)((int)&DAT_100df0a0 + uVar7 + 1);
            *pbVar13 = *pbVar13 | 4;
          }
          pBVar1 = pBVar9 + 1;
          pBVar9 = pBVar9 + 2;
        } while (*pBVar1 != 0);
      }
      do {
        pbVar13 = (byte *)((int)&DAT_100df0a0 + uVar8 + 1);
        *pbVar13 = *pbVar13 | 8;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0xff);
      DAT_100df1a4 = FUN_1000ca7b(CodePage);
      DAT_100def8c = 1;
    }
    DAT_100def80 = 0;
    DAT_100def84 = 0;
    DAT_100def88 = 0;
  }
  else {
    if (DAT_100ded2c == 0) {
      uVar14 = 0xffffffff;
      goto LAB_1000ca22;
    }
LAB_1000ca10:
    FUN_1000caae();
  }
LAB_1000ca15:
  FUN_1000cad7();
LAB_1000c8ab:
  uVar14 = 0;
LAB_1000ca22:
  FUN_10009fde(0x19);
  return uVar14;
}

