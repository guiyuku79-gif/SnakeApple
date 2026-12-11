# include <Siv3D.hpp> // Siv3D v0.6.16

struct IntVec {
	int32 x;
	int32 y;
};

// プレイヤークラス
struct Player
{
	int32 playerX = 0;
	int32 playerY = 0;

	int32 playerDirection = 0;

	Texture texture{ U"😃"_emoji };

	int32 playerLen = 1;

	Array<IntVec> playerLog = { IntVec{ 0,0 } };

	bool isAlive = true;

	// プレイヤーの状態を更新する関数
	void update()
	{
		if (KeyLeft.pressed() && playerDirection != 0) {
			playerDirection = 2;
		}
		if (KeyRight.pressed() && playerDirection != 2 ) {
			playerDirection = 0;
		}
		if (KeyUp.pressed() && playerDirection != 3) {
			playerDirection = 1;
		}
		if (KeyDown.pressed() && playerDirection != 1) {
			playerDirection = 3;
		}

		if (playerDirection == 0) {
			if (isHit(playerX + 1, playerY)) {
				isAlive = false;
				return;
			}
			playerX++;
		}
		if (playerDirection == 2) {
			if (isHit(playerX - 1, playerY)) {
				isAlive = false;
				return;
			}
			playerX--;
		}
		if (playerDirection == 1) {
			if (isHit(playerX, playerY-1)) {
				isAlive = false;
				return;
			}
			playerY--;
		}
		if (playerDirection == 3) {
			if (isHit(playerX, playerY + 1)) {
				isAlive = false;
				return;
			}
			playerY++;
		}

		playerX = (playerX+10)%10;
		playerY = (playerY+10)%10;

		//プレイヤーが動いたものを記録
		playerLog.push_front(IntVec{ playerX,playerY });
		if (playerLog.size() > playerLen + 1) {
			playerLog.pop_back();
		}

	}

	// プレイヤーを描く関数
	void draw() const
	{
		//texture.scaled(0.3).drawAt(Vec2{ 175 + playerX*50 ,75 + playerY*50 });
		for (int32 i = 0; i < playerLen; i++) {
			texture.scaled(0.3).drawAt(Vec2{ 175 + playerLog[i].x * 50,75 + playerLog[i].y * 50 });
		}

	}

	bool isHit(int32 newX,int32 newY) {
		newX = newX % 10;
		newY = newY % 10;
		for (int32 i = 1; i < playerLen; i++) {
			if (playerLog[i].x == newX && playerLog[i].y == newY) {
				return true;
			}
		}
		return false;
	}

	void getApple() {
		playerLen += 1;
	}
};

struct Apple {
	IntVec pos = IntVec{ 0,5 };
	Texture texture{ U"🍎"_emoji };

	void changePos(Player& player) {
		bool flag = false;
		while (!flag) {
			flag = true;
			pos = IntVec{ Random(0,9),Random(0,9) };

			for (const auto& pPos : player.playerLog) {
				if (pPos.x == pos.x && pPos.y == pos.y) {
					flag = false;
				}
			}
		}
	}

	void update(Player& player) {
		if (pos.x == player.playerX && pos.y == player.playerY) {
			changePos(player);
			player.getApple();
		}
	}

	void draw() const
	{
		texture.scaled(0.3).drawAt(Vec2{ 175 + pos.x * 50 ,75 + pos.y * 50 });
	}
};


void Main()
{
	Scene::SetBackground(ColorF{ 0.6, 0.8, 0.7 });

	Player player;

	Apple apple;
	double accumulatedtime = 0.0;

	while (System::Update())
	{
		for (int32 y = 0; y < 10; y++) {
			for (int32 x = 0; x < 10; x++) {
				Rect(152 + x*50, 52 + y*50, 46).draw(Palette::Beige);
			}
		}

		accumulatedtime += Scene::DeltaTime();

		if (accumulatedtime > 0.5 && player.isAlive) {
			accumulatedtime -= 0.5;
			player.update();
		}

		player.draw();

		apple.update(player);

		apple.draw();

		ClearPrint();
		//デバッグ用
		Print(player.isAlive);
		
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
