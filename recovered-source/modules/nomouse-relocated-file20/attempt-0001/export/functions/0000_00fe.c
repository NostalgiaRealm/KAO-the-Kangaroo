/* Module: nomouse-relocated-file20; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 0000:00fe FUN_0000_00fe
 * Signature and identifiers may be inferred. Body: 0000:00fe-0000:01da
 * Decompiler message: 
 */

/* WARNING: This function may have set the stack pointer */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl16far FUN_0000_00fe(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 in_AX;
  uint uVar3;
  undefined2 in_CX;
  int iVar4;
  undefined2 in_DX;
  undefined2 in_BX;
  undefined2 unaff_BP;
  undefined2 unaff_SI;
  undefined2 *puVar5;
  undefined2 unaff_DI;
  undefined2 *puVar6;
  undefined2 unaff_ES;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte in_CF;
  undefined1 uVar7;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_OF;
  byte in_NT;
  
                    /* WARNING: Read-only address (ram,0x0000010f) is written */
                    /* WARNING: Read-only address (ram,0x0000011a) is written */
                    /* WARNING: Read-only address (ram,0x0000011c) is written */
                    /* WARNING: Read-only address (ram,0x00000120) is written */
                    /* WARNING: Read-only address (ram,0x00000124) is written */
                    /* WARNING: Read-only address (ram,0x00000128) is written */
                    /* WARNING: Read-only address (ram,0x0000012c) is written */
                    /* WARNING: Read-only address (ram,0x00000130) is written */
  DAT_0000_3efd =
       (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | 0x200 | (uint)(in_TF & 1) * 0x100 |
       (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 | (uint)(in_AF & 1) * 0x10 |
       (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1);
  DAT_0000_3efb = 0;
  puVar6 = (undefined2 *)0x96;
  puVar5 = (undefined2 *)0x0;
  DAT_0000_0090 = (undefined1 *)register0x00000010;
  DAT_0000_0092 = unaff_SS;
  DAT_0000_0094 = in_AX;
  uRam0000010f = unaff_DS;
  uRam0000011a = unaff_ES;
  uRam0000011c = in_BX;
  uRam00000120 = in_CX;
  uRam00000124 = in_DX;
  uRam00000128 = unaff_SI;
  uRam0000012c = unaff_DI;
  uRam00000130 = unaff_BP;
  for (iVar4 = 0x12; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar2 = *puVar1;
  }
  puVar5 = (undefined2 *)0x80;
  for (iVar4 = 4; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar6;
    puVar6 = puVar6 + 1;
    puVar1 = puVar5;
    puVar5 = puVar5 + 1;
    *puVar2 = *puVar1;
  }
  DAT_0000_3ef9 = 0x1557;
  DAT_0000_3ef7 = 0x15a;
  FUN_0000_2fbc();
  uVar7 = 0;
  s_NOMOUSE_SP_0000_0003[9] = '\x18';
  s_NOMOUSE_SP_0000_0003[10] = ')';
  _nomouse_relocated_file20_entry = 0x2d37;
  uRam00000010 = 0x2d3a;
  uRam00000018 = 0x2d08;
  uRam00000020 = 0x2d3f;
  s_NOMOUSE_SP_0000_0003[0xb] = '\0';
  s_NOMOUSE_SP_0000_0003[0xc] = '\0';
  uRam00000002 = 0;
  uRam00000012 = 0;
  uRam0000001a = 0;
  uRam00000022 = 0;
                    /* WARNING: Read-only address (ram,0x0000013a) is written */
  uRam0000013a = 0;
  DAT_0000_3ef7 = 0x19e;
  FUN_0000_2ed2();
  DAT_0000_3ef7 = 0x1a4;
  FUN_0000_2ef7();
  DAT_0000_3ef7 = 0x1a7;
  FUN_0000_308e();
  DAT_0000_3ef7 = 0x1aa;
  FUN_0000_30e3();
  DAT_0000_3ef7 = 0x1ad;
  FUN_0000_124c();
  DAT_0000_3ef7 = 0;
  if ((bool)uVar7) {
    FUN_0000_2d94();
    return;
  }
  DAT_0000_3ef7 = 0x1ba;
  FUN_0000_13f1();
  DAT_0000_3ef7 = 0x1bd;
  FUN_0000_12cf();
  uVar3 = 0x3d12;
  if (cRam0000005f == '\0') {
    uVar3 = 0x3d00;
  }
  DAT_0000_3ef7 = 0;
  DAT_0000_3ef5 = CONCAT11((char)(uVar3 % 0),(char)(uVar3 / 0));
  DAT_0000_3ef3 = (undefined2 *)&DAT_0000_3ef5;
  return;
}

