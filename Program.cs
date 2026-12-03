using System;
using System.Numerics;
using System.Runtime.InteropServices;


namespace RPS
{
    public class Player
    {
        [DllImport("rpsEngine.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int PlayGame(int player, out int aiMove);

        static void Main()
        {
            while (true)
            {
                Console.Write("Item: ");
                string player = Console.ReadLine();
                string[] fruits = { "Paper", "Rock", "Scissors" };


                // Returns 1 because lists start counting at 0
                int index = Array.IndexOf(fruits, player);
                int aimove = 0;
                if (index >= 0)
                {
                    Console.WriteLine(fruits[index]);
                    int result = PlayGame(index, out aimove);
                    //string ai_result = string.Join("Paper", "Rock", "Scissors", result);
                    Console.WriteLine(result);
                    continue;
                }
                else
                {
                    Console.WriteLine("Choice not found!");
                }

            }
        }

    }
}
