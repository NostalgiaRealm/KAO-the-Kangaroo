/* Module: nomouse-relocated-cs1000; SHA256: ccaaa6a61f9cde57d2d7f8d76357041859d51966b655a6a4203f820dd2fed44f
 * Function: 1000:0000 nomouse_relocated_cs1000_entry
 * Signature and identifiers may be inferred. Body: 1000:0000-1000:0002
 * Decompiler message: 
 */

/* WARNING: This function may have set the stack pointer */

void __cdecl16far nomouse_relocated_cs1000_entry(void)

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
  
                    /* WARNING: Read-only address (ram,0x0001010f) is written */
                    /* WARNING: Read-only address (ram,0x0001011a) is written */
                    /* WARNING: Read-only address (ram,0x0001011c) is written */
                    /* WARNING: Read-only address (ram,0x00010120) is written */
                    /* WARNING: Read-only address (ram,0x00010124) is written */
                    /* WARNING: Read-only address (ram,0x00010128) is written */
                    /* WARNING: Read-only address (ram,0x0001012c) is written */
                    /* WARNING: Read-only address (ram,0x00010130) is written */
  DAT_1000_3efd =
       (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | 0x200 | (uint)(in_TF & 1) * 0x100 |
       (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 | (uint)(in_AF & 1) * 0x10 |
       (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1);
  DAT_1000_3efb = 0x1000;
  puVar6 = (undefined2 *)0x96;
  puVar5 = (undefined2 *)0x0;
  DAT_1000_0090 = (undefined1 *)register0x00000010;
  DAT_1000_0092 = unaff_SS;
  DAT_1000_0094 = in_AX;
  uRam0001010f = unaff_DS;
  uRam0001011a = unaff_ES;
  uRam0001011c = in_BX;
  uRam00010120 = in_CX;
  uRam00010124 = in_DX;
  uRam00010128 = unaff_SI;
  uRam0001012c = unaff_DI;
  uRam00010130 = unaff_BP;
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
  DAT_1000_3ef9 = 0x1557;
  DAT_1000_3ef7 = 0x15a;
  FUN_1000_2fbc();
  uVar7 = 0;
  uRam0000000c = 0x2918;
  uRam00000000 = 0x2d37;
  uRam00000010 = 0x2d3a;
  uRam00000018 = 0x2d08;
  uRam00000020 = 0x2d3f;
  uRam0000000e = 0x1000;
  uRam00000002 = 0x1000;
  uRam00000012 = 0x1000;
  uRam0000001a = 0x1000;
  uRam00000022 = 0x1000;
                    /* WARNING: Read-only address (ram,0x0001013a) is written */
  uRam0001013a = 0x1000;
  DAT_1000_3ef7 = 0x19e;
  FUN_1000_2ed2();
  DAT_1000_3ef7 = 0x1a4;
  FUN_1000_2ef7();
  DAT_1000_3ef7 = 0x1a7;
  FUN_1000_308e();
  DAT_1000_3ef7 = 0x1aa;
  FUN_1000_30e3();
  DAT_1000_3ef7 = 0x1ad;
  FUN_1000_124c();
  DAT_1000_3ef7 = 0x1000;
  if ((bool)uVar7) {
    FUN_1000_2d94();
    return;
  }
  DAT_1000_3ef7 = 0x1ba;
  FUN_1000_13f1();
  DAT_1000_3ef7 = 0x1bd;
  FUN_1000_12cf();
  uVar3 = 0x3d12;
  if (DAT_1000_005f == '\0') {
    uVar3 = 0x3d00;
  }
  DAT_1000_3ef7 = 0x1000;
  DAT_1000_3ef5 = CONCAT11((char)(uVar3 % 0),(char)(uVar3 / 0));
  DAT_1000_3ef3 = 0x3ef5;
  return;
}

