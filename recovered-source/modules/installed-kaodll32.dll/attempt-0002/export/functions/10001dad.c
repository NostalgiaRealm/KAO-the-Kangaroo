/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10001dad FUN_10001dad
 * Signature and identifiers may be inferred. Body: 10001dad-10001dd5
 * Decompiler message: 
 */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Instruction at (ram,0x10001eb0) overlaps instruction at (ram,0x10001eaf)
    */

void FUN_10001dad(void)

{
  uint *puVar1;
  byte *pbVar2;
  byte bVar3;
  uint uVar4;
  float10 fVar6;
  char cVar7;
  byte bVar13;
  int iVar8;
  int *piVar9;
  uint *puVar10;
  undefined3 uVar14;
  int iVar12;
  char extraout_CL;
  char *pcVar15;
  undefined4 *extraout_ECX;
  byte bVar16;
  byte bVar18;
  int extraout_EDX;
  uint uVar17;
  byte bVar20;
  int unaff_EBX;
  uint uVar19;
  char *unaff_ESI;
  char *unaff_EDI;
  bool bVar21;
  char in_AF;
  undefined2 in_FPUControlWord;
  ushort uVar22;
  undefined2 in_FPUTagWord;
  undefined2 in_FPULastInstructionOpcode;
  undefined4 in_FPUDataPointer;
  undefined4 uVar23;
  float10 extraout_ST0;
  undefined8 uVar24;
  int iStack_8c;
  int iStack_88;
  undefined4 uStack_84;
  byte *in_stack_ffffff80;
  uint uVar5;
  int *piVar11;
  
  iVar8 = FUN_1000a641(8,0);
  piVar9 = (int *)(iVar8 + -0x55dcacf7);
  *piVar9 = *piVar9 + extraout_EDX;
  if (!SCARRY1((byte)piVar9,-4)) {
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  bVar20 = (byte)((uint)iStack_8c >> 8);
  pbRam0120dca5 = in_stack_ffffff80;
  in_stack_ffffff80[iStack_8c * 2 + 0x3a10017a] =
       in_stack_ffffff80[iStack_8c * 2 + 0x3a10017a] + bVar20 + (3 < (byte)piVar9);
  bVar16 = *in_stack_ffffff80;
  *in_stack_ffffff80 = *in_stack_ffffff80 + (byte)iStack_88;
  pcVar15 = (char *)CONCAT31((int3)((uint)uStack_84 >> 8),0xb8);
  *pcVar15 = *pcVar15 + (char)((uint)in_stack_ffffff80 >> 8) + CARRY1(bVar16,(byte)iStack_88);
  *(int *)in_stack_ffffff80 = *(int *)in_stack_ffffff80 + iStack_88;
  uVar24 = func_0x20013f21(unaff_EDI);
  uVar17 = (uint)((ulonglong)uVar24 >> 0x20);
  puVar10 = (uint *)uVar24;
  *(byte *)puVar10 = (byte)*puVar10 | bVar20;
  bVar16 = (byte)((ulonglong)uVar24 >> 0x20);
  if ((POPCOUNT((byte)*puVar10) & 1U) == 0) {
    *unaff_EDI = *unaff_EDI + bVar16;
  }
  else {
    (&DAT_100155d8)[unaff_EBX + uVar17] = (&DAT_100155d8)[unaff_EBX + uVar17] + bVar20;
  }
  uVar19 = CONCAT31((int3)((uint)iStack_8c >> 8),(byte)iStack_8c | *(byte *)((int)puVar10 + 0x7a));
  uVar4 = *puVar10;
  uVar5 = *puVar10;
  *puVar10 = *puVar10 + uVar17;
  uVar14 = (undefined3)((ulonglong)uVar24 >> 8);
  if (*puVar10 == 0 || SCARRY4(uVar5,uVar17) != (int)*puVar10 < 0) {
    cRamc76635ba = (char)uVar24 + 'z' + CARRY4(uVar4,uVar17);
    piVar9 = (int *)CONCAT31(uVar14,cRamc76635ba);
    *piVar9 = *piVar9 + uVar17;
    out((short)((ulonglong)uVar24 >> 0x20),piVar9);
    *unaff_ESI = *unaff_ESI + extraout_CL + (*(byte *)(uVar17 + 1) < bVar20);
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  bVar18 = (byte)((ulonglong)uVar24 >> 0x28);
  piVar9 = (int *)CONCAT31(uVar14,0x1b);
  uVar23 = 0x10001e84;
  fVar6 = (float10)*(float *)(unaff_EBX + 1);
  uVar22 = (ushort)(extraout_ST0 < fVar6) << 8 | (ushort)(NAN(extraout_ST0) || NAN(fVar6)) << 10 |
           (ushort)(extraout_ST0 == fVar6) << 0xe;
  pbVar2 = (byte *)(unaff_EDI + uVar19 + 0x155d894);
  bVar21 = CARRY1(*pbVar2,bVar16) || CARRY1(*pbVar2 + bVar16,CARRY1(bVar18,bVar16));
  *pbVar2 = *pbVar2 + bVar16 + CARRY1(bVar18,bVar16);
  pbVar2 = (byte *)((int)piVar9 + 0x155f051);
  bVar20 = *pbVar2;
  bVar13 = (byte)((ulonglong)uVar24 >> 8);
  bVar3 = *pbVar2;
  *pbVar2 = bVar3 + bVar13 + bVar21;
  pcVar15 = (char *)(uVar19 + 0x8fe0b677);
  *pcVar15 = *pcVar15 + bVar13 + (CARRY1(bVar20,bVar13) || CARRY1(bVar3 + bVar13,bVar21));
  if (*pcVar15 != '\0') {
    *piVar9 = *piVar9 + CONCAT22((short)((ulonglong)uVar24 >> 0x30),CONCAT11(bVar18 + bVar16,bVar16)
                                );
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar24 = func_0x6f101ff6();
  uVar17 = (uint)((ulonglong)uVar24 >> 0x20);
  puVar10 = (uint *)uVar24;
  puVar1 = (uint *)(unaff_EDI + 0x18f52150);
  bVar21 = *puVar1 < uVar19;
  *puVar1 = *puVar1 - uVar19;
  piVar9 = *(int **)(unaff_EBX + -100);
  if (extraout_ECX == (undefined4 *)0x0) {
    bVar21 = CARRY4(*puVar10,uVar17);
    *puVar10 = *puVar10 + uVar17;
  }
  unaff_ESI[0x100155e5] = unaff_ESI[0x100155e5] + (char)uVar24 + bVar21;
  piVar11 = piVar9 + -6;
  iVar8 = *piVar11;
  *(char *)piVar11 = (char)*piVar11 + '0';
  if (!SBORROW1((char)iVar8,-0x30)) {
    *puVar10 = *puVar10 + uVar17;
    cVar7 = in((short)((ulonglong)uVar24 >> 0x20));
    piVar11 = (int *)CONCAT31((int3)((ulonglong)uVar24 >> 8),cVar7);
    *piVar11 = *piVar11 + uVar17;
    piVar11 = (int *)(CONCAT22((short)((ulonglong)uVar24 >> 0x10),CONCAT11(in_AF << 4,cVar7)) |
                     0x4600);
    *(undefined2 *)(extraout_ECX + -3) = in_FPUControlWord;
    *(ushort *)(extraout_ECX + -2) = uVar22;
    *(undefined2 *)(extraout_ECX + -1) = in_FPUTagWord;
    extraout_ECX[2] = in_FPUDataPointer;
    *extraout_ECX = uVar23;
    *(undefined2 *)((int)extraout_ECX + 6) = in_FPULastInstructionOpcode;
    *piVar11 = *piVar11 + uVar17;
    iVar8 = *piVar9;
    *(int *)(unaff_EDI + 1) = *piVar9;
    iVar12 = CONCAT31((int3)((uint)piVar11 >> 8),cVar7 + 'x');
    piVar9 = (int *)(iVar12 + 1);
    pcVar15 = (char *)(iVar12 + 0x7b);
    *pcVar15 = *pcVar15 + '\x01';
    *piVar9 = *piVar9 + uVar17 + iVar8;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  puVar10 = puVar10 + 0x16;
  *puVar10 = *puVar10 << 0x10 | *puVar10 >> 0x10;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

