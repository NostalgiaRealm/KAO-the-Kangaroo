/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401e01 thunk_FUN_004922e0
 * Signature and identifiers may be inferred. Body: 00401e01-00401e05
 * Decompiler message: 
 */

void thunk_FUN_004922e0(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 auStack_80 [24];
  undefined4 uStack_20;
  undefined4 *puStack_1c;
  char *pcStack_18;
  
  iVar1 = *param_1;
  iVar4 = 0;
  if (iVar1 == 1) {
    puVar5 = &DAT_0058d5a8;
    do {
      if (puVar5[6] == 1) {
        pcStack_18 = (char *)0x1;
        uStack_20 = 0x492312;
        puStack_1c = puVar5;
        thunk_FUN_004790a0();
      }
      puVar5 = puVar5 + 0x38;
    } while ((int)puVar5 < 0x5a95a8);
    DAT_005ab27c = 0;
  }
  pcStack_18 = (char *)0x4;
  puStack_1c = &DAT_005a95a8;
  uStack_20 = 0x492337;
  thunk_FUN_00418140();
  if (0 < DAT_005a95a8) {
    puVar5 = &DAT_0057fe10;
    do {
      puStack_1c = puVar5 + -4;
      pcStack_18 = (char *)0x8c;
      uStack_20 = 0x49235a;
      thunk_FUN_00418140();
      if (iVar1 == 1) {
        if ((puVar5[0x1a] == 0) || ((puVar5[0x1e] & DAT_004d2d48) != DAT_004d2d48)) {
          puVar5[0x1b] = 0xffffffff;
        }
        else {
          DAT_005a95b0 = (undefined1)puVar5[0x1c];
          switch(puVar5[0x1c]) {
          case 0:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00479c10();
            puVar5[0x1b] = uVar2;
            break;
          case 1:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047a8c0();
            puVar5[0x1b] = uVar2;
            break;
          default:
            pcStack_18 = s_Not_defined_Particle_Class_004ddf5c;
            puStack_1c = (undefined4 *)0x4929e3;
            thunk_FUN_0042ec60();
            puVar5[0x1b] = 0xffffffff;
            break;
          case 3:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047ae20();
            puVar5[0x1b] = uVar2;
            break;
          case 4:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047b500();
            puVar5[0x1b] = uVar2;
            break;
          case 5:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047bb70();
            puVar5[0x1b] = uVar2;
            break;
          case 6:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047c020();
            puVar5[0x1b] = uVar2;
            break;
          case 7:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047c640();
            puVar5[0x1b] = uVar2;
            break;
          case 8:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047cb80();
            puVar5[0x1b] = uVar2;
            break;
          case 9:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047d260();
            puVar5[0x1b] = uVar2;
            break;
          case 10:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047e300();
            puVar5[0x1b] = uVar2;
            break;
          case 0xb:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047ea50();
            puVar5[0x1b] = uVar2;
            break;
          case 0xc:
            puVar5[0x1b] = 0;
            break;
          case 0xd:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047f400();
            puVar5[0x1b] = uVar2;
            break;
          case 0xe:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0047fb00();
            puVar5[0x1b] = uVar2;
            break;
          case 0xf:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00480110();
            puVar5[0x1b] = uVar2;
            break;
          case 0x10:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004809e0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x11:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004811c0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x12:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00481aa0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x13:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00482060();
            puVar5[0x1b] = uVar2;
            break;
          case 0x15:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00482860();
            puVar5[0x1b] = uVar2;
            break;
          case 0x16:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004832b0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x17:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00483be0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x18:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00484330();
            puVar5[0x1b] = uVar2;
            break;
          case 0x19:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00484820();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1a:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00484e80();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1b:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004853e0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1c:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004856c0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1d:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00485850();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1e:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00485d60();
            puVar5[0x1b] = uVar2;
            break;
          case 0x1f:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00486720();
            puVar5[0x1b] = uVar2;
            break;
          case 0x20:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00486b20();
            puVar5[0x1b] = uVar2;
            break;
          case 0x21:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00487870();
            puVar5[0x1b] = uVar2;
            break;
          case 0x22:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00488c30();
            puVar5[0x1b] = uVar2;
            break;
          case 0x23:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048a850();
            puVar5[0x1b] = uVar2;
            break;
          case 0x24:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00489530();
            puVar5[0x1b] = uVar2;
            break;
          case 0x25:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048b550();
            puVar5[0x1b] = uVar2;
            break;
          case 0x26:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048be00();
            puVar5[0x1b] = uVar2;
            break;
          case 0x27:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048bb40();
            puVar5[0x1b] = uVar2;
            break;
          case 0x28:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048d500();
            puVar5[0x1b] = uVar2;
            break;
          case 0x29:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048ddc0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2a:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048caa0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2b:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048e2d0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2c:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048e650();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2d:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048eb10();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2e:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048f060();
            puVar5[0x1b] = uVar2;
            break;
          case 0x2f:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048f8d0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x30:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_0048fba0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x31:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004903a0();
            puVar5[0x1b] = uVar2;
            break;
          case 0x32:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00490a80();
            puVar5[0x1b] = uVar2;
            break;
          case 0x33:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_00490f50();
            puVar5[0x1b] = uVar2;
            break;
          case 0x34:
            pcStack_18 = (char *)0x0;
            puVar6 = puVar5;
            puVar7 = auStack_80;
            for (iVar3 = 0x1a; iVar3 != 0; iVar3 = iVar3 + -1) {
              *puVar7 = *puVar6;
              puVar6 = puVar6 + 1;
              puVar7 = puVar7 + 1;
            }
            uVar2 = thunk_FUN_004914b0();
            puVar5[0x1b] = uVar2;
          }
        }
      }
      iVar4 = iVar4 + 1;
      puVar5 = puVar5 + 0x23;
    } while (iVar4 < DAT_005a95a8);
  }
  return;
}

