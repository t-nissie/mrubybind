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
このフォークしたmrubybindの下に勝手に作った例題subdirectoryでは、
超簡単な等速直線運動をするだけのシミュレーションのC++プログラムを
mrubybindを使ってrubyスクリプトからコントロールできるようにします。
マイコンを使ったハードウェアに「組み込む」のではなく、
PCのプログラムに「組み込む」かんじです。

本例題は[mrubyファミリ (組み込み向け軽量Ruby) Advent Calendar 2026](https://qiita.com/advent-calendar/2026/mruby-family)
の2026年12月20日分でもあります。
2024年に
[mrubyをC言語のシミュレーションのプログラムに組み込んでDSLとして利用する](https://gist.github.com/t-nissie/8b0ebccab3fe41ada28ea0e7fb0b6c23)
という記事をgistに書きました。
しかし、そこで例示したプログラムでは物理シミュレーションのコア部分とmruby関連部分とが強く結合しすぎていました。
そこでこの例題subdirectoryではmrubybindを利用してコア部分とmruby関連部分との分離を試みます。
C++だけで動かしたり、DSLを容易に別言語に変更できるくらい弱く結合した実装を目標とします。
基本的にこの`README.md`を読めばよいように、この`README.md`と2024年の記事の`!mruby.md`とには重複があります。

mrubybindについては
[C++のクラスやメソッドを半自動的にmrubyに変換(bind)してくれるmrubybindを調査](https://gist.github.com/t-nissie/a2eeabc18c4cd5b010f89890ff30dc5f)
も参照してください。

たとえばシミュレーターの入力ファイル`v10.constantv`はこんなかんじです：
```Ruby
#!./constantvmruby
#-*-Ruby-*-
##
puts("#BEGIN #{$0}")
puts("#i     t         x        T")
v10 = Constantv.new(ARGV[0].to_f, ARGV[1].to_f)
STDOUT << v10.to_a << "\n"
(0..3).each{|i|
  v10.evolve(time_step: 2.0*0.5**i)
  STDOUT << v10.to_a << "\n"
}
v10.evolve(  time_step: 0.125, temperature: 30.0)
STDOUT << v10.to_a << "\n"
puts("#END   #{PROGRAM_NAME}")
#Local variables:
#  compile-command: "./v10.constantv 10.0 25.0"
#End:
```
このように入力ファイルの先頭にshebangを付けて実行可能にすることもできます。


この文書の著者の西松は週末に
Fortranで[強誘電体のシミュレーター](http://loto.sourceforge.net/feram/)を書いたりしています。
ユーザさんはわがままで外部電場や外部応力や温度を時間の関数として自由に設定したがります。
そんな時にRubyで自由にシミュレーションをコントロールできたら便利だと思って、
[RuFerr](https://github.com/t-nissie/ruferr/)というプロジェクトを始めたのですが、ぜんぜん進んでいません。


要件
----
シミュレーターにDSLを導入するにあたって次のような要件があると思います。

* 独自の文法でなく、よく知られたスクリプト言語にして説明を大幅に削減する。
* スクリプト言語のバージョンアップなどで混乱を招かないために、スクリプト言語はプログラムに組み込まれていること。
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
LinuxでもWindowsのCygwinでもmacOSでも

* gcc（Cコンパイラ）
* rake（RubyといっしょにインストールされるRuby版make）
* doxygen（ソースコードのコメントからドキュメントを生成するツール）
* graphviz（グラフ構造の画像を描いてくれるツール）

があれば

    git clone https://github.com/mruby/mruby.git
    cd mruby
    CC=gcc rake
    rake doc
    build/host/bin/mruby --version   #動作確認
    build/host/bin/mruby-config --cxx             #後にMakefileに書き込むC++コンパイラ
    build/host/bin/mruby-config --cflags          #後にMakefileに書き込むFLAGSを確認
    build/host/bin/mruby-config --libmruby-path   #後にMakefileでリンクするアーカイブファイルを確認

で簡単にコンパイルできます。


mrubyを組み込んだ超簡単なシミュレーションのプログラム
---------------------------------------------
等速直線運動をするだけの「シミュレーション」の例です。

### 1. C++ だけで実装（コア部分）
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
constantmvruby.ccの中のRubyコードでConstantvCXXクラスを継承してConstantvクラスを作っています。
Constantvクラスでキーワード引数を使えるようにしています。
C/C++でキーワード引数を受け取るmrubyメソッドを直接書くのは手間がかかりますが、
**「コア機能はC++でバインドし、
キーワード引数などの使いやすいインターフェースはmruby側の継承クラスで被せる」** という構成にすると実装が非常に楽になります。

    Makefile
    constantv-class.cc
    constantv-class.h
    constantvmruby.cc
    v10.constantv   #シミュレーションをするスクリプト

Makefileの中のCXX, CFLAGS, CPPFLAGS, LDFLAGSなどを適宜編集して、ためしに

    MRUBY=../../mruby/mruby make constantvmruby
    ./constantvmruby v10.constantv 10.0 25.0
    ./v10.constantv 10.0 25.0

とコンパイルして動かしてみてください。`MRUBY`がコンパイル済みのmruby一式が置かれているディレクトリです。
`./plot.gp && epstopdf plot.eps`で[Gnuplot](https://sourceforge.net/projects/gnuplot/)のプロットもできます。
入力の`v10.constantv`に故意に文法エラーやキーワード引数のスペルミスを入れると
エラーメッセージとともに止まることも試してみてください。
タイムステップと温度をそのキーワード引数で任意に変更できます。
キーワード引数`temperature:`を与えなければ前回のイテレーションから温度を変更しません。
ただし、本シミュレーションでは温度は飾りです。
温度は等速直線運動になんら影響を与えません。


まとめ
------
C++言語でmrubyを組み込んだ
超簡単な等速直線運動をするだけのシミュレーションのプログラムを書いてみました。
Rubyスクリプトからシミュレーションをコントロールする雰囲気は出せたと思います。
mrubybindでC++で書かれたConstantvCXXクラスを簡単にmrubyで使えるようにしています。
それにより物理シミュレーションのコア部分とmruby関連部分とを分離しています。
Rubyで柔軟に制御できるシミュレーション、CAD、画像処理、エディタなどさまざまなアプリができてくるとよいですね。

![](plot.png)
