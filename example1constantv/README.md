mrubyをシミュレーションのプログラムに組み込んでDSLとして利用するときmrubybindでコアとmruby関連部分とを疎結合にする
=================================================================================================
シミュレーション、CAD、画像処理、ゲーム、テキストエディタなどのアプリで
[Tcl](https://wiki.tcl-lang.org/page/embedded),
Scheme ([TinyScheme](https://en.wikipedia.org/wiki/TinyScheme),
[Extension Language Kit](https://en.wikipedia.org/wiki/Extension_Language_Kit), etc),
[Lua](https://en.wikipedia.org/wiki/List_of_applications_using_Lua),
Python, LISPなどが
domain-specific language (DSL) として採用されていて、
パラメーターサーチ、
繰り返し処理、
機能拡張、
シナリオの記述、
カスタマイズ、
自動化など
複雑な処理をしたい時に便利なことがあります。
この[forkしたmrubybind](https://github.com/t-nissie/mrubybind)の下に勝手に作った例題サブディレクトリでは、
超簡単な等速直線運動をするだけのシミュレーションのC++プログラムを
mrubybindを使ってrubyスクリプトからコントロールできるようにします。
マイコンを使ったハードウェアに「組み込む」のではなく、
PCのプログラムに「組み込む」かんじです。

本例題は[mrubyファミリ (組み込み向け軽量Ruby) Advent Calendar 2026](https://qiita.com/advent-calendar/2026/mruby-family)
の2026年12月20日分でもあります。
2024年に
[mrubyをC言語のシミュレーションのプログラムに組み込んでDSLとして利用する](https://gist.github.com/t-nissie/8b0ebccab3fe41ada28ea0e7fb0b6c23)
という記事を書きました。
しかし、そこで例示したプログラムでは物理シミュレーションのコア部分とmruby関連部分とが強く結合しすぎていました。
そこでこの例題サブディレクトリではmrubybindを利用してコア部分とmruby関連部分との分離を試みます。
C++だけで動かしたり、DSLを容易に別言語に変更できるくらい弱く結合した実装を目標とします。
基本的にこの`README.md`だけを読めばよいように、この`README.md`と2024年の記事の`!mruby.md`とには重複があります。

mrubybindのforkの歴史については
[C++のクラスやメソッドを半自動的にmrubyに変換(bind)してくれるmrubybindを調査](https://gist.github.com/t-nissie/a2eeabc18c4cd5b010f89890ff30dc5f)
も参照してください。

たとえばシミュレーターの入力ファイル`v10.constantv`はこんなかんじです：
```Ruby
#!./constantvmruby
# -*-Ruby-*-
# Usage:   ./v10.constantv <velocity> <temperature>
# Example: ./v10.constantv 10.0 25.0
##
puts("#BEGIN #{$0}")
puts("#i     t         x        T")
v10 = Constantv.new(ARGV[0].to_f, ARGV[1].to_f)
STDOUT << v10.to_a << "\n"
(0..3).each{|i|
  STDOUT << v10.evolve(time_step: 2.0*0.5**i).to_a << "\n"
}
STDOUT << v10.evolve(  time_step: 0.125, temperature: 30.0).to_a << "\n"
puts("#END   #{PROGRAM_NAME}")
#Local variables:
#  compile-command: "./v10.constantv 10.0 25.0"
#End:
```
このように入力ファイルの先頭にshebang (`#!`)を付けて実行可能にすることもできます。

この文書の著者の西松は週末に
Fortranで[強誘電体のシミュレーター](http://loto.sourceforge.net/feram/)を書いたりしています。
ユーザさんはわがままで外部電場や外部応力や温度を時間の関数として自由に設定したがります。
そんな時にRubyで自由にシミュレーションをコントロールできたら便利だと思って、
[RuFerr](https://github.com/t-nissie/ruferr/)というプロジェクトを始めたのですが、ぜんぜん進んでいません。


要件
----
シミュレーターにDSLを導入するにあたって次のような要件があると思います。

* 独自の文法でなく、よく知られたスクリプト言語にして説明を大幅に削減する。
* スクリプト言語のバージョンアップなどで混乱を招かないために、スクリプト言語はプログラムに組み込まれていること。スクリプト言語が共有ライブラとして外部にあるのもよくないかもしれません。
* キーワード引数を使ってパラメーターを簡単に与えられる。
* キーワード引数の綴り間違いを含め、文法エラーを適切に指摘してくれる。
* Rubyスクリプトと同様に`$0`や`$PROGRAM_NAME`や`ARGV[]`が使える。
* `#`以降がRubyスクリプトと同様にコメントになる。

これらの要件を満たすにはmrubyがうってつけだと思います。


読むべきモノ
------------
以下を読めば見よう見まねでmrubyとmrubybindとを使ってプログラミングができます。

* まつもとゆきひろ直伝 組込Ruby「mruby」のすべて 総集編 Kindle版
* mrubyのドキュメント、特に mruby/doc/capi/html/mruby_8h.html 。
* mruby/mrbgems/mruby-bin-mruby/tools/mruby/mruby.c
* mruby/examples/mrbgems/cdata_extension_example/src/example.c
* ../README.md（mrubybindのマニュアル）と ../test/ 内のコード。


mrubyのコンパイル
----------------
gcc（Cコンパイラ）とrake（RubyといっしょにインストールされるRuby版make）とを用意して

    git clone https://github.com/mruby/mruby.git
    cd mruby
    CC=gcc rake
    rake doc   # 要 doxygen and graphviz
    build/host/bin/mruby --version   #動作確認
    build/host/bin/mruby-config --cxx             #後にMakefileに書き込むC++コンパイラ
    build/host/bin/mruby-config --cflags          #後にMakefileに書き込むFLAGSを確認
    build/host/bin/mruby-config --libmruby-path   #後にMakefileでリンクするアーカイブファイルを確認

でmrubyは簡単にコンパイルできます。
doxygenはソースコードのコメントからドキュメントを生成するツールです。
graphvizはグラフ構造の画像を描いてくれるツールです。

2026年末現在Cygwinでコンパイルするためには[パッチ](https://gist.github.com/t-nissie/f0fdc185e963e67fbbe736306f28ef41)が必要です。

macOSではMacPortsかHomebrewでインストールしたgcc/g++がよいようです。


mrubyを組み込んだ超簡単なシミュレーションのプログラム
---------------------------------------------
等速直線運動をするだけの「シミュレーション」の例です。

### 1. C++だけで実装（コア部分）
物理シミュレーションのコアとなる`ConstantvCXX`クラスを定義して動かします。

    Makefile
    constantv-class.cc
    constantv-class.h
    constantvcxx.cc

ためしに

    make constantvcxx
    ./constantvcxx 10.0 25.0

とコンパイルして動かしてみてください。

### 2. mrubybindでConstantvCXXクラスを使う
mrubybindでConstantvCXXクラスを使う
constantvmvruby.ccの中のRubyコードでConstantvCXXクラスを継承してConstantvクラスを作っています。
`Constantv#evolve()`メソッドではキーワード引数を使えるようにしています。
さらに`return self`を加えてメソッドチェーンができるようにもしています。
C/C++でキーワード引数を受け取るmrubyメソッドを直接書くのは手間がかかりますが、
**「コア機能はC++でシンプルに実装して、キーワード引数などの使いやすいインターフェースはmruby側の継承クラスで被せる」**
という構成にするとプログラミングが非常に楽になります。

    Makefile
    constantv-class.cc   # C++版と共通
    constantv-class.h    # C++版と共通
    constantvmruby.cc
    v10.constantv   #シミュレーションをするスクリプト

Makefileの中のCXX, CFLAGS, CPPFLAGS, LDFLAGSなどを適宜編集して、ためしに

    make constantvmruby MRUBY=../../mruby/mruby 
    ./constantvmruby v10.constantv 10.0 25.0
    ./v10.constantv 10.0 25.0

とコンパイルして動かしてみてください。`MRUBY`がコンパイル済みのmruby一式が置かれているディレクトリです。
`./plot.gp && epstopdf plot.eps`で[GNUPLOT](https://sourceforge.net/projects/gnuplot/)のプロットもできます（下の図）。
入力の`v10.constantv`に故意に文法エラーやキーワード引数のスペルミスを入れると
エラーメッセージとともに止まることも試してみてください。
`evolve()`メソッドではタイムステップと温度をそのキーワード引数で任意に変更できます。
キーワード引数`temperature:`を与えなければ前回のイテレーションから温度を変更しません。
ただし、本シミュレーションでは温度は飾りです。
温度は等速直線運動になんら影響を与えません。

速度と「初期」温度とをコマンドライン引数で与えて、それが可能なことを示しています。
実用的にはC++なら[popt](https://github.com/rpm-software-management/popt/releases)、
mrubyならOptionParser的なものを使うとよいでしょう。

実行例：

    $ ./constantvmruby v10.constantv 10.0 25.0
    #BEGIN v10.constantv
    #i     t         x        T
     0     0.000     0.00    25.00
     1     2.000    20.00    25.00
     2     3.000    30.00    25.00
     3     3.500    35.00    25.00
     4     3.750    37.50    25.00
     5     3.875    38.75    30.00
    #END   v10.constantv

![](plot.png)

図： `./plot.gp && epstopdf plot.eps`と実行するとplot.epsとplot.pdfができます。

まとめ
------
C++言語でmrubyを組み込んだ
超簡単な等速直線運動をするだけのシミュレーションのプログラムを書いてみました。
Rubyスクリプトからシミュレーションをコントロールする雰囲気は出せたと思います。
mrubybindでC++で書かれたConstantvCXXクラスを簡単にmrubyで使えるようにしています。
それにより物理シミュレーションのコア部分とmruby関連部分とを分離しています。
Rubyで柔軟に制御できるシミュレーション、CAD、画像処理、エディタなどさまざまなアプリができてくるとよいですね。

