#include <stdio.h>

int main(void) {
	{
		struct Example_Struct {
			int a;
			float b;
		};
		union Example_Union {
			int a;
			float b;
		};

		struct Example_Struct example_struct;
		union Example_Union example_union;

		example_struct.a = 0xCDCDCDCD;
		example_struct.b = 99.789f;

		example_union.a = 0xCDCDCDCD;
		example_union.b = 99.789f;

		printf("Example Struct -> a: %d; b: %.3f\n", example_struct.a, example_struct.b);
		printf("Example Union -> a: %d; b: %.3f\n", example_union.a, example_union.b);

		/*
			 As you can see when the first example prints, the a value is different in both
			 despite us setting them to the same values.
			 Why is this?
			 Well, because a struct is a collection of data
			 and a union is an interpretation of data.
			 a & b in the union both exist in the same exact place.
			 So when you set any member of a union, you're actually setting ALL members in a sense,
			 because they're all in the same spot.
		*/
	}

	{
		/*
			 So, when can a union be useful?
			 It can be useful when you're trying to minimize memory usage
			 Or it can be useful when you want THE SAME memory to be interpreted differently in different scenarios.
		*/

		union Color {
			int icolor[4]; /* RGBA -> 0 - 255 */
			float fcolor[4]; /* RGBA -> 0.0 - 1.0 */
		};

		/*
			 Depending on what drawing function you're passing a color to,
			 you may want the value represented differently.
			 So you could use the same Color union all over,
			 but the context of the function would decide which it uses.

			 void example_draw(Color color) {
				// This function uses the float variety
				raw_draw((Vector2) { 1, 1 }, color.fcolor)
			 }
		*/
	}

	{
		/*
			 In the cases where you want some structure to have
			 type-dependent data, and you don't want all the data to exist together,
			 you can use a union to accomplish this.
		*/

		enum Entity_Type {
			Entity_Type_Player,
			Entity_Type_Enemy_Standard,
			Entity_Type_Enemy_Beserker
		};

		struct Player {
			int player_happiness;
		};

		struct Enemy_Standard {
			int fear;
		};

		struct Enemy_Beserker {
			int rage;
			int just_a_chill_guy_value;
		};

		struct Entity {
			float position[2];
			int health;
			/* Other stats that are global to all */
			/* Here's the part that makes the magic happen
				 We use the enum to "tag" our union.
			*/
			enum Entity_Type type; /* This tells us the entity type, and thus, what member of the union to look into */
			/*
				 This is an anonymous union, it has no name, and all of its members are pulled into the higher scope
				 Technically, anonymous unions are a C11 feature.
				 You can use them in earlier versions, which is why this is compiled as non-pedantic gnu89.
			*/
			union {
				struct Player player;
				struct Enemy_Standard standard_enemy;
				struct Enemy_Beserker beserker;
				/* Every member here exists at the same spot in memory and are therefore exclusive
					 Just remember there are no safeguards to stop you from accessing the "wrong" one.
					 This is what the "tag" that we called "type" is for, it will tell you which one to use.
				*/
			};
		};

		struct Entity entity;
		entity.position[0] = 100;
		entity.position[1] = 100;
		entity.health = 83;
		/* Setting our tag \/ */
		entity.type = Entity_Type_Enemy_Beserker;
		/* Setting our data in the union */
		entity.beserker.rage = 50;
		entity.beserker.just_a_chill_guy_value = 0;

		printf("\n\n");
		/* Now that the data is set, we can use it later on like this */
		switch (entity.type) { /* We switch on the "tag", this not only lets us do type specific behavior, but know what union member to access */
		case Entity_Type_Enemy_Beserker:
			/* We now know it's safe to access beserker members */
			if (entity.beserker.rage >= 70) {
				/* This won't run */
				printf("I am NOT a chill guy right now!\n");
			}
		}

		/*
			 Now to really show off the fact that a union is just interpretation,
			 I'm going to purposely access the wrong member of the union,
			 set a value there,
			 and then retrieve a value from the correct one.
		*/
		/*
			 As you can see, I'm setting fear in standard_enemy, which exists at the same spot as 'anger' in beserker
			 And since they exist at the same spot, setting fear in standard enemy
			 is the same as setting anger in beserker
		*/
		entity.standard_enemy.fear = 89;

		switch(entity.type) {
		case Entity_Type_Enemy_Beserker:
			if (entity.beserker.rage >= 70) {
				/* This will run despite us never setting beserker rage explicitly, since all the memory is shared in the union */
				printf("I am NOT a chill guy right now!\n");
			}
		}
	}

	return 0;
}
