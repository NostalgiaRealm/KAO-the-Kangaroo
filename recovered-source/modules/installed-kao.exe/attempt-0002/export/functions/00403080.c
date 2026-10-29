/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403080 thunk_FUN_00475bd0
 * Signature and identifiers may be inferred. Body: 00403080-00403084
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00475bd0(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 auStack_80 [20];
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined *puStack_28;
  float fStack_24;
  float fStack_20;
  undefined4 uStack_1c;
  char *pcStack_18;
  int iStack_4;
  
  fStack_20 = DAT_0058cbf0 * 1.5;
  pcStack_18 = (char *)0x0;
  uStack_1c = 0;
  DAT_005a95b4 = 0;
  DAT_0057fdec = 0;
  fStack_24 = DAT_0058cbf0;
  puStack_28 = &DAT_0057fdd8;
  uStack_2c = DAT_0058d0f8;
  _DAT_0057fdd8 = 0xc77fff00;
  _DAT_0057fddc = 0xc77fff00;
  _DAT_0057fde0 = 0xc77fff00;
  uStack_30 = 0x475c2a;
  DAT_004dc864 = thunk_FUN_0049e620();
  DAT_005aaf88 = 0;
  _DAT_005aaf8c = 0;
  iStack_4 = 0;
  if (0 < DAT_005a95a8) {
    puVar3 = &DAT_0057fe10;
    do {
      puVar3[0x1a] = puVar3[0x1d];
      if ((puVar3[0x1d] != 0) && ((puVar3[0x1e] & DAT_004d2d48) == DAT_004d2d48)) {
        DAT_005a95b0 = (undefined1)puVar3[0x1c];
        switch(puVar3[0x1c]) {
        case 0:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00479c10();
          break;
        case 1:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047a8c0();
          break;
        default:
          pcStack_18 = s_Not_defined_Particle_Class_004ddf5c;
          uStack_1c = 0x476206;
          thunk_FUN_0042ec60();
          uVar1 = 0xffffffff;
          break;
        case 3:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047ae20();
          break;
        case 4:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047b500();
          break;
        case 5:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047bb70();
          break;
        case 6:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047c020();
          break;
        case 7:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047c640();
          break;
        case 8:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047cb80();
          break;
        case 9:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047d260();
          break;
        case 10:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047e300();
          break;
        case 0xb:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047ea50();
          break;
        case 0xc:
          uVar1 = 0;
          break;
        case 0xd:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047f400();
          break;
        case 0xe:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0047fb00();
          break;
        case 0xf:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00480110();
          break;
        case 0x10:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004809e0();
          break;
        case 0x11:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004811c0();
          break;
        case 0x12:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00481aa0();
          break;
        case 0x13:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00482060();
          break;
        case 0x15:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00482860();
          break;
        case 0x16:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004832b0();
          break;
        case 0x17:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00483be0();
          break;
        case 0x18:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00484330();
          break;
        case 0x19:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00484820();
          break;
        case 0x1a:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00484e80();
          break;
        case 0x1b:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004853e0();
          break;
        case 0x1c:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004856c0();
          break;
        case 0x1d:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00485850();
          break;
        case 0x1e:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00485d60();
          break;
        case 0x1f:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00486720();
          break;
        case 0x20:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00486b20();
          break;
        case 0x21:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00487870();
          break;
        case 0x22:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00488c30();
          break;
        case 0x23:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048a850();
          break;
        case 0x24:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00489530();
          break;
        case 0x25:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048b550();
          break;
        case 0x26:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048be00();
          break;
        case 0x27:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048bb40();
          break;
        case 0x28:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048d500();
          break;
        case 0x29:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048ddc0();
          break;
        case 0x2a:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048caa0();
          break;
        case 0x2b:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048e2d0();
          break;
        case 0x2c:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048e650();
          break;
        case 0x2d:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048eb10();
          break;
        case 0x2e:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048f060();
          break;
        case 0x2f:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048f8d0();
          break;
        case 0x30:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_0048fba0();
          break;
        case 0x31:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004903a0();
          break;
        case 0x32:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00490a80();
          break;
        case 0x33:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_00490f50();
          break;
        case 0x34:
          pcStack_18 = (char *)0x0;
          puVar4 = puVar3;
          puVar5 = auStack_80;
          for (iVar2 = 0x1a; iVar2 != 0; iVar2 = iVar2 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
          }
          uVar1 = thunk_FUN_004914b0();
        }
        puVar3[0x1b] = uVar1;
      }
      iStack_4 = iStack_4 + 1;
      puVar3 = puVar3 + 0x23;
    } while (iStack_4 < DAT_005a95a8);
  }
  return;
}

