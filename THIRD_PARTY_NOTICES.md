# Third-Party Notices — PARETOPATH

Proyek utama (kode sumber, desain antarmuka, kompilasi data, dan dokumentasi)
oleh **Kelompok 5 TRSE 2026 OFF C** dengan hak cipta tahun 2026, dan diatur
oleh `LICENSE` dengan skema **All Rights Reserved**.

File ini mencantumkan atribusi dan lisensi untuk komponen pihak ketiga yang
ikut disertakan atau dimuat oleh proyek. File ini tidak mengubah `LICENSE`
dan tidak memberi izin penggunaan terhadap karya proyek utama. Bila ada
ketidakkonsistenan antara teks lisensi pihak ketiga dan ringkasan dalam file
ini, teks lisensi asli dari pemegang hak cipta/pihak penerbit yang berlaku.

## 1. Ringkasan komponen pihak ketiga

| Komponen | Versi / lokasi | Lisensi | Atribusi | Catatan |
|:---------|:--------------|:--------|:---------|:--------|
| nlohmann/json | 3.12.0 — `utils/json.hpp` | MIT | Niels Lohmann dan kontributor | Header C++ tunggal; disertakan di repositori, namun saat ini tidak di-include oleh sumber build utama |
| Hedley | 15 — di dalam `utils/json.hpp` | CC0-1.0 | Evan Nemerson | Library makro dan assert portabilitas kompiler |
| Google Abseil (potongan kode) | Potongan di dalam `utils/json.hpp` | MIT **dan** Apache-2.0 | The Abseil Authors | Potongan utilitas untuk `integer_sequence` dan sejenisnya |
| ranges-v3 (potongan kode) | Potongan di dalam `utils/json.hpp` | Boost Software License 1.0 | Eric Niebler dan kontributor | `priority_tag`/`static_const`; sebagian merujuk Elements of Programming, libc++, dan SGI STL |
| fast_float | Potongan di dalam `utils/json.hpp` | MIT (versi asli juga tersedia di bawah Apache-2.0 dan Boost) | Daniel Lemire dan kontributor | Konversi angka; dipakai di bawah MIT |
| simdjson | Potongan di dalam `utils/json.hpp` | MIT (versi asli juga tersedia di bawah Apache-2.0) | Daniel Lemire, Geoff Langdale, John Keiser, dan kontributor | Pemeriksaan UTF-8 vektor `lookup4`; dipakai di bawah MIT |
| Zmij | Potongan di dalam `utils/json.hpp` | MIT | Victor Zverovich; kontribusi Xiang JunBo dan Dougall Johnson | Konversi `double` ke teks terpendek; tabel pangkat sepuluh |
| Kode Björn Hoehrmann | Potongan di dalam `utils/json.hpp` | MIT | Björn Hoehrmann | Kode parser/DFA dan string |
| `boost::hash_combine` | Potongan di dalam `utils/json.hpp` | Boost Software License 1.0 | Kontributor Boost | Fungsi penggabungan hash |
| `is_complete_type` (Xiang Fan) | Potongan di dalam `utils/json.hpp` | Bagian dari nlohmann/json (MIT) | Xiang Fan, dengan izin penggunaan | Kode dari artikel Microsoft; dipakai dalam nlohmann/json |
| Tailwind CSS (`@tailwindcss/browser`) | v4 — dimuat dari jsDelivr di `web/index.html` | MIT | Tailwind Labs, Inc. | Framework CSS utility |
| Font Outfit | Google Fonts — dimuat di `web/index.html` | SIL Open Font License 1.1 | The Outfit Project Authors (2021) | Font; tidak dibundling, dimuat dari Google Fonts |
| jsDelivr dan Google Fonts | Layanan penyajian | Syarat layanan masing-masing | jsDelivr / Google Fonts | Bukan library kode; berguna untuk kelengkapan atribusi |
| CMake, kompiler C++, Python, Node | Toolchain build | Lisensi toolchain masing-masing | Para pemegang toolchain | Tidak ikut terdistribusi sebagai bagian kode proyek; tidak ada dependensi npm/pip untuk aplikasi |

`utils/json.hpp` saat ini tidak di-include oleh `CMakeLists.txt` atau sumber di
`src/`; file tersebut tetap tersertakan di repositori. Bila file itu dihapus atau
tidak lagi didistribusikan, bagian atribusi untuk nlohmann/json dan komponen
ternyata dapat ditinjau ulang. Bila file itu tetap ada atau digunakan, lisensi
di bawah berlaku untuk isi file tersebut.

## 2. Keterangan per komponen

### 2.1 nlohmann/json 3.12.0 dan komponen di dalamnya

`utils/json.hpp` adalah header tunggal nlohmann/json versi 3.12.0, berlisensi
MIT, Copyright (c) 2013-2026 Niels Lohmann. Header ini memuat atau menerima
kode dari beberapa proyek pihak ketiga:

- **Hedley** (Evan Nemerson) — CC0-1.0. Hedley menyediakan makro portabilitas
  dan deteksi fitur kompiler.
- **Google Abseil** (The Abseil Authors) — kode potongan di bawah lisensi
  **MIT AND Apache-2.0**. Lisensi ganda berarti penerima boleh memilih salah
  satu syarat yang berlaku, tetapi harus mematuhi pilihan itu.
- **ranges-v3** (Eric Niebler dan kontributor) — potongan `priority_tag` dan
  `static_const` di bawah **Boost Software License 1.0**. ranges-v3 juga
  menerima materi dari Alex Stepanov's *Elements of Programming*, Howard
  Hinnant's libc++, dan SGI STL; lihat proyek ranges-v3 untuk detail lebih lanjut.
- **fast_float** (Daniel Lemire dan kontributor) — potongan konversi angka
  di bawah **MIT**. Versi aslinya juga tersedia di bawah Apache-2.0 dan Boost
  Software License, tetapi proyek ini memakainya di bawah MIT.
- **simdjson** (Daniel Lemire, Geoff Langdale, John Keiser, dan kontributor)
  — pemeriksaan UTF-8 `utf8_lookup4` di bawah **MIT**. Versi aslinya juga
  tersedia di bawah Apache-2.0, tetapi proyek ini memakainya di bawah MIT.
- **Zmij** (Victor Zverovich) — konversi `double` ke teks terpendek di bawah
  **MIT**. Zmij mencantumkan Xiang JunBo (kandidat pendek tanpa pembagian) dan
  Dougall Johnson (tabel pangkat sepuluh terkompresi). Tabel pangkat sepuluh
  juga merujuk tabel pada `pow5_table.hpp`.
- **Björn Hoehrmann** — kode parser/DFA dan string di bawah **MIT**.
- **Xiang Fan** — implementasi `is_complete_type` dari artikel Microsoft,
  digunakan dengan izin. Kode ini menjadi bagian dari nlohmann/json dan tunduk
  pada lisensi MIT nlohmann/json.
- **Boost `hash_combine`** — algoritma penggabungan hash di bawah
  **Boost Software License 1.0**.

Selain itu, ada contoh kode dekoder half-precision float dari RFC 8949,
Appendix D. RFC 8949 adalah dokumen standar IETF/RFC Editor, bukan library
kode yang memiliki lisensi terpisah untuk tujuan atribusi file ini.

### 2.2 Tailwind CSS

`web/index.html` memuat `@tailwindcss/browser@4` dari jsDelivr:
`https://cdn.jsdelivr.net/npm/@tailwindcss/browser@4`.

Tailwind CSS di bawah lisensi **MIT**, Copyright (c) Tailwind Labs, Inc.
Tailwind bukan bagian kode proyek; file CSS/JS diundang saat halaman dibuka.
Jika CDN tidak tersedia, styling dapat terganggu.

### 2.3 Font Outfit

`web/index.html` memuat font **Outfit** dari Google Fonts:
`https://fonts.googleapis.com/css2?family=Outfit:wght@400;500;600;700&display=swap`.

Font Outfit Copyright 2021 The Outfit Project Authors
(`https://github.com/Outfitio/Outfit-Fonts`) dan dilisensikan di bawah
**SIL Open Font License, Version 1.1**. Font tidak dibundling ke proyek; ia
dimuat dari Google Fonts. Syarat OFL tetap berlaku bila font atau turunannya
didistribusikan.

### 2.4 Layanan dan toolchain

- **jsDelivr** dan **Google Fonts** adalah layanan penyampaian konten, bukan
  library proyek. Penggunaan mereka tunduk pada syarat layanan dan kebijakan
  penyedia.
- **CMake**, kompiler C++ (GCC/Clang/MSVC), Python, dan Node.js adalah
  toolchain/build tooling, bukan dependensi runtime yang ikut terdistribusi.
  Masing-masing memiliki lisensi dan persyaratan sendiri. Aplikasi tidak
  memakai paket npm/pip pihak ketiga; skrip Python memakai pustaka standar
  Python, dan `tools/export_map.js` memakai modul bawaan Node (`fs`, `path`,
  `vm`).

Tidak ada `package.json`, `composer.json`, atau `requirements.txt` yang
menyimpan dependensi aplikasi. Deteksi ini mencakup: `utils/json.hpp` sebagai
kode vendored, CDN Tailwind/Google Fonts di `web/index.html`, serta toolchain
build. Tidak ada `node_modules` atau virtual environment yang ikut dilacak.

## 3. Teks lisensi

### 3.1 MIT License

Berikut teks MIT yang dipakai untuk nlohmann/json, fast_float (dipakai di bawah
MIT), simdjson (dipakai di bawah MIT), Zmij, kode Björn Hoehrmann, dan Tailwind
CSS. Hak cipta masing-masing komponen dicantumkan pada tabel dan bagian
keterangan di atas.

```text
MIT License

Copyright (c) the respective component authors listed in this file.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

### 3.2 Apache License 2.0

Berikut teks Apache License 2.0 yang berlaku untuk potongan Google Abseil
(MIT AND Apache-2.0) dan tersedia bagi fast_float/simdjson dalam versi aslinya.

```text
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/

   TERMS AND CONDITIONS FOR USE, REPRODUCTION, AND DISTRIBUTION

   1. Definitions.

      "License" shall mean the terms and conditions for use, reproduction,
      and distribution as defined by Sections 1 through 9 of this document.

      "Licensor" shall mean the copyright owner or entity authorized by
      the copyright owner that is granting the License.

      "Legal Entity" shall mean the union of the acting entity and all
      other entities that control, are controlled by, or are under common
      control with that entity. For purposes of this definition, "control"
      means (i) the power, direct or indirect, to direct or manage the
      entity, whether by contract or otherwise, or (ii) ownership of
      fifty percent (50%) or more of the outstanding shares, or
      (iii) beneficial ownership of such entity.

      "You" (or "Your") shall mean an individual or Legal Entity
      exercising permissions granted by this License.

      "Source" form shall mean the preferred form for making modifications,
      including but not limited to software source code, documentation
      source, and configuration files.

      "Object" form shall mean any form resulting from mechanical
      transformation or translation of a Source form, including but
      not limited to compiled object code, generated documentation,
      and conversions to other media types.

      "Work" shall mean the work of authorship, whether in Source or
      Object form, made available under the License, as indicated by a
      copyright notice that is included in or attached to the work
      (an example is provided in the Appendix below).

      "Derivative Works" shall mean any work, whether in Source or Object
      form, that is based on (or derived from) the Work and for which
      the editorial revisions, annotations, elaborations, or other
      modifications represent, as a whole, an original work of authorship.
      For purposes of this License, Derivative Works shall not include
      works that remain separable from, or merely link (or bind by name)
      to the interfaces of, the Work and Derivative Works thereof.

      "Contribution" shall mean any work of authorship, including
      the original version of the Work and any modifications or additions
      to that Work or Derivative Works thereof, that is intentionally
      submitted to Licensor for inclusion in the Work by the copyright owner
      or by an individual or Legal Entity authorized to submit on behalf of
      the copyright owner. For purposes of this definition, "submitted"
      means any form of electronic, verbal, or written communication sent
      to the Licensor or its representatives, including but not limited to
      communication on electronic mailing lists, source code control systems,
      and issue tracking systems that are managed by, or on behalf of, the
      Licensor for the purpose of discussing and improving the Work, but
      excluding communication that is conspicuously marked or otherwise
      designated in writing by the copyright owner as "Not a Contribution."

      "Contributor" shall mean Licensor and any individual or Legal Entity
      on behalf of whom a Contribution has been received by Licensor and
      subsequently incorporated within the Work.

   2. Grant of Copyright License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      copyright license to reproduce, prepare Derivative Works of,
      publicly display, publicly perform, sublicense, and distribute the
      Work and such Derivative Works in Source or Object form.

   3. Grant of Patent License. Subject to the terms and conditions of
      this License, each Contributor hereby grants to You a perpetual,
      worldwide, non-exclusive, no-charge, royalty-free, irrevocable
      (except as stated in this section) patent license to make, have made,
      use, offer to sell, sell, import, and otherwise transfer the Work,
      where such license applies only to those patent claims licensable
      by such Contributor that are necessarily infringed by their
      Contribution(s) alone or by combination of their Contribution(s)
      with the Work to which such Contribution(s) was submitted. If You
      institute patent litigation against any entity (including a
      cross-claim or counterclaim in a lawsuit) alleging that the Work
      or a Contribution incorporated within the Work constitutes direct
      or contributory patent infringement, then any patent licenses
      granted to You under this License for that Work shall terminate
      as of the date such litigation is filed.

   4. Redistribution. You may reproduce and distribute copies of the
      Work or Derivative Works thereof in any medium, with or without
      modifications, and in Source or Object form, provided that You
      meet the following conditions:

      (a) You must give any other recipients of the Work or
          Derivative Works a copy of this License; and

      (b) You must cause any modified files to carry prominent notices
          stating that You changed the files; and

      (c) You must retain, in the Source form of any Derivative Works
          that You distribute, all copyright, patent, trademark, and
          attribution notices from the Source form of the Work,
          excluding those notices that do not pertain to any part of
          the Derivative Works; and

      (d) If the Work includes a "NOTICE" text file as part of its
          distribution, then any Derivative Works that You distribute
          must include a readable copy of the attribution notices contained
          within such NOTICE file, excluding those notices that do not
          pertain to any part of the Derivative Works, in at least one
          of the following places: within a NOTICE text file distributed
          as part of the Derivative Works; within the Source form or
          documentation, if provided along with the Derivative Works; or,
          within a display generated by the Derivative Works, if and
          wherever such third-party notices normally appear. The contents
          of the NOTICE file are for informational purposes only and
          do not modify the License. You may add Your own attribution
          notices within Derivative Works that You distribute, alongside
          or as an addendum to the NOTICE text from the Work, provided
          that such additional attribution notices cannot be construed
          as modifying the License.

      You may add Your own copyright statement to Your modifications and
      may provide additional or different license terms and conditions
      for use, reproduction, or distribution of Your modifications, or
      for any such Derivative Works as a whole, provided Your use,
      reproduction, and distribution of the Work otherwise complies with
      the conditions stated in this License.

   5. Submission of Contributions. Unless You explicitly state otherwise,
      any Contribution intentionally submitted for inclusion in the Work
      by You to the Licensor shall be under the terms and conditions of
      this License, without any additional terms or conditions.
      Notwithstanding the above, nothing herein shall supersede or modify
      the terms of any separate license agreement you may have executed
      with Licensor regarding such Contributions.

   6. Trademarks. This License does not grant permission to use the trade
      names, trademarks, service marks, or product names of the Licensor,
      except as required for reasonable and customary use in describing
      the origin of the Work and reproducing the content of the NOTICE file.

   7. Disclaimer of Warranty. Unless required by applicable law or
      agreed to in writing, Licensor provides the Work (and each
      Contributor provides its Contributions) on an "AS IS" BASIS,
      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
      implied, including, without limitation, any warranties or conditions
      of TITLE, NON-INFRINGEMENT, MERCHANTABILITY, or FITNESS FOR A
      PARTICULAR PURPOSE. You are solely responsible for determining the
      appropriateness of using or redistributing the Work and assume any
      risks associated with Your exercise of permissions under this License.

   8. Limitation of Liability. In no event and under no legal theory,
      whether in tort (including negligence), contract, or otherwise,
      unless required by applicable law (such as deliberate and grossly
      negligent acts) or agreed to in writing, shall any Contributor be
      liable to You for damages, including any direct, indirect, special,
      incidental, or consequential damages of any character arising as
      a result of this License or out of the use or inability to use the
      Work (including but not limited to damages for loss of goodwill,
      work stoppage, computer failure or malfunction, or any and all
      other commercial damages or losses), even if such Contributor
      has been advised of the possibility of such damages.

   9. Accepting Warranty or Additional Liability. While redistributing
      the Work or Derivative Works thereof, You may choose to offer,
      and charge a fee for, acceptance of support, warranty, indemnity,
      or other liability obligations and/or rights consistent with this
      License. However, in accepting such obligations, You may act only
      on Your own behalf and on Your sole responsibility, not on behalf
      of any other Contributor, and only if You agree to indemnify,
      defend, and hold each Contributor harmless for any liability
      incurred by, or claims asserted against, such Contributor by reason
      of your accepting any such warranty or additional liability.

   END OF TERMS AND CONDITIONS

   APPENDIX: How to apply the Apache License to your work.

      To apply the Apache License to your work, attach the following
      boilerplate notice, with the fields enclosed by brackets "[]"
      replaced with your own identifying information. (Don't include the
      brackets!)  The text should be enclosed in the appropriate comment
      syntax for the file format. We also recommend that a file or class
      name and description of purpose be included on the same "printed
      page" as the copyright notice for easier identification within
      third-party archives.

   Copyright [yyyy] [name of copyright owner]

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
```

### 3.3 CC0 1.0 Universal

Berikut teks CC0 1.0 untuk Hedley.

```text
Creative Commons Legal Code

CC0 1.0 Universal

    CREATIVE COMMONS CORPORATION IS NOT A LAW FIRM AND DOES NOT PROVIDE
    LEGAL SERVICES. DISTRIBUTION OF THIS DOCUMENT DOES NOT CREATE AN
    ATTORNEY-CLIENT RELATIONSHIP. CREATIVE COMMONS PROVIDES THIS
    INFORMATION ON AN "AS-IS" BASIS. CREATIVE COMMONS MAKES NO WARRANTIES
    REGARDING THE USE OF THIS DOCUMENT OR THE INFORMATION OR WORKS
    PROVIDED HEREUNDER, AND DISCLAIMS LIABILITY FOR DAMAGES RESULTING FROM
    THE USE OF THIS DOCUMENT OR THE INFORMATION OR WORKS PROVIDED
    HEREUNDER.

Statement of Purpose

The laws of most jurisdictions throughout the world automatically confer
exclusive Copyright and Related Rights (defined below) upon the creator
and subsequent owner(s) (each and all, an "owner") of an original work of
authorship and/or a database (each, a "Work").

Certain owners wish to permanently relinquish those rights to a Work for
the purpose of contributing to a commons of creative, cultural and
scientific works ("Commons") that the public can reliably and without
fear of later claims of infringement build upon, modify, incorporate in
other works, reuse and redistribute as freely as possible in any form
whatsoever and for any purposes, including without limitation commercial
purposes. These owners may contribute to the Commons to promote the ideal
of a free culture and the further production of creative works, or to gain
reputation or greater distribution of their Work in part through the use
and efforts of others.

For these and/or other purposes and motivations, and without any
expectation of additional consideration or compensation, the person
associating CC0 with a Work (the "Affirmer"), to the extent that he or she
is an owner of Copyright and Related Rights in the Work, voluntarily
elects to apply CC0 to the Work and publicly distribute the Work under its
terms, with knowledge of his or her Copyright and Related Rights in the
Work and the meaning and intended legal effect of CC0 on those rights.

1. Copyright and Related Rights. A Work made available under CC0 may be
protected by copyright and related or neighboring rights ("Copyright and
Related Rights"). Copyright and Related Rights include, but are not
limited to, the following:

  i. the right to reproduce, adapt, distribute, perform, display,
     communicate, and translate a Work;
 ii. moral rights retained by the original author(s) and/or performer(s);
iii. publicity and privacy rights pertaining to a person's image or
     likeness depicted in a Work;
 iv. rights protecting against unfair competition in regards to a Work,
     subject to the limitations in paragraph 4(a), below;
  v. rights protecting the extraction, dissemination, use and reuse of data
     in a Work;
 vi. database rights (such as those arising under Directive 96/9/EC of the
     European Parliament and of the Council of 11 March 1996 on the legal
     protection of databases, and under any national implementation
     thereof, including any amended or successor version of such
     directive); and
vii. other similar, equivalent or corresponding rights throughout the
     world based on applicable law or treaty, and any national
     implementations thereof.

2. Waiver. To the greatest extent permitted by, but not in contravention
of, applicable law, Affirmer hereby overtly, fully, permanently,
irrevocably and unconditionally waives, abandons, and surrenders all of
Affirmer's Copyright and Related Rights and associated claims and causes
of action, whether now known or unknown (including existing as well as
future claims and causes of action), in the Work (i) in all territories
worldwide, (ii) for the maximum duration provided by applicable law or
treaty (including future time extensions), (iii) in any current or future
medium and for any number of copies, and (iv) for any purpose whatsoever,
including without limitation commercial, advertising or promotional
purposes (the "Waiver"). Affirmer makes the Waiver for the benefit of each
member of the public at large and to the detriment of Affirmer's heirs and
successors, fully intending that such Waiver shall not be subject to
revocation, rescission, cancellation, termination, or any other legal or
equitable action to disrupt the quiet enjoyment of the Work by the public
as contemplated by Affirmer's express Statement of Purpose.

3. Public License Fallback. Should any part of the Waiver for any reason
be judged legally invalid or ineffective under applicable law, then the
Waiver shall be preserved to the maximum extent permitted taking into
account Affirmer's express Statement of Purpose. In addition, to the
extent the Waiver is so judged Affirmer hereby grants to each affected
person a royalty-free, non transferable, non sublicensable, non exclusive,
irrevocable and unconditional license to exercise Affirmer's Copyright and
Related Rights in the Work (i) in all territories worldwide, (ii) for the
maximum duration provided by applicable law or treaty (including future
time extensions), (iii) in any current or future medium and for any number
of copies, and (iv) for any purpose whatsoever, including without
limitation commercial, advertising or promotional purposes (the "License").
The License shall be deemed effective as of the date CC0 was applied by
Affirmer to the Work. Should any part of the License for any reason be
judged legally invalid or ineffective under applicable law, such partial
invalidity or ineffectiveness shall not invalidate the remainder of the
License, and in such case Affirmer hereby affirms that he or she will not
(i) exercise any of his or her remaining Copyright and Related Rights in
the Work or (ii) assert any associated claims and causes of action with
respect to the Work, in either case contrary to Affirmer's express Statement
of Purpose.

4. Limitations and Disclaimers.

 a. No trademark or patent rights held by Affirmer are waived, abandoned,
    surrendered, licensed or otherwise affected by this document.
 b. Affirmer offers the Work as-is and makes no representations or
    warranties of any kind concerning the Work, express, implied,
    statutory or otherwise, including without limitation warranties of
    title, merchantability, fitness for a particular purpose, non
    infringement, or the absence of latent or other defects, accuracy, or
    the present or absence of errors, whether or not discoverable, all to
    the greatest extent permissible under applicable law.
 c. Affirmer disclaims responsibility for clearing rights of other persons
    that may apply to the Work or any use thereof, including without
    limitation any person's Copyright and Related Rights in the Work.
    Further, Affirmer disclaims responsibility for obtaining any necessary
    consents, permissions or other rights required for any use of the
    Work.
 d. Affirmer understands and acknowledges that Creative Commons is not a
    party to this document and has no duty or obligation with respect to
    this CC0 or use of the Work.
```

### 3.4 Boost Software License 1.0

Berikut teks Boost Software License 1.0 untuk potongan ranges-v3 dan
`boost::hash_combine`.

```text
Boost Software License - Version 1.0 - August 17th, 2003

Permission is hereby granted, free of charge, to any person or organization
obtaining a copy of the software and accompanying documentation covered by
this license (the "Software") to use, reproduce, display, distribute,
execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to
do so, all subject to the following:

The copyright notices in the Software and this entire statement, including
the above license grant, this restriction and the following disclaimer,
must be included in all copies of the Software, in whole or in part, and
all derivative works of the Software, unless such copies or derivative
works are solely in the form of machine-executable object code generated by
a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT
SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE BE LIABLE
FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.
```

### 3.5 SIL Open Font License 1.1

Berikut teks OFL 1.1 untuk font Outfit.

```text
Copyright 2021 The Outfit Project Authors (https://github.com/Outfitio/Outfit-Fonts)

This Font Software is licensed under the SIL Open Font License, Version 1.1.
This license is copied below, and is also available with a FAQ at:
https://scripts.sil.org/OFL


-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font creation
efforts of academic and linguistic communities, and to provide a free and
open framework in which fonts may be shared and improved in partnership
with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply
to any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components as
distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to, deleting,
or substituting -- in part or in whole -- any of the components of the
Original Version, by changing formats or by porting the Font Software to
a new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components,
in Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the corresponding
Copyright Holder. This restriction only applies to the primary font name as
presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts
to remain under this license does not apply to any document created
using the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.
```

## 4. Catatan penutup

- Atribusi di atas berlaku untuk komponen yang disertakan/dimuat pada
  versi proyek ini. Bila satu komponen dihapus, diganti, atau versinya
  berubah, perbarui tabel dan teks lisensi yang relevan.
- Lisensi proyek utama tetap `LICENSE` (All Rights Reserved). File ini
  hanya untuk kewajiban atribusi lisensi pihak ketiga.
- Untuk pertanyaan tentang lisensi pihak ketiga, hubungi pemegang hak
  cipta/pihak penerbit komponen tersebut, bukan hanya Penulis proyek.
