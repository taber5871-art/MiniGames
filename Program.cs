using Avalonia;
using System;
using System.Runtime.InteropServices;
using Avalonia.Controls;
using Avalonia.Interactivity;

namespace randomutils;

// UI
public partial class MainWindow : Window
{
    public int Player_choice;
    private void OnStartGameClick(object? sender, RoutedEventArgs e)
    {
        Settings.IsVisible = false;
        StartGame.IsVisible = false;
        Smile.IsVisible = false;
        Input.IsVisible = false;
        RPS.IsVisible = true;

    }

    private void OnRockClicked(object? sender, RoutedEventArgs e)
    {
        RPS.IsVisible = false;
        WinOrLose.IsVisible = true;
        Player_choice = (int)Engine.Choice.Rock;
        Player.RunGameLoop(this);
    }

    private void OnPaperClicked(object? sender, RoutedEventArgs e)
    {
        RPS.IsVisible = false;
        WinOrLose.IsVisible = true;
        Player_choice = (int)Engine.Choice.Paper;
        Player.RunGameLoop(this);
    }

    private void OnScissorsClicked(object? sender, RoutedEventArgs e)
    {
        RPS.IsVisible = false;
        WinOrLose.IsVisible = true;
        Player_choice = (int)Engine.Choice.Scissors;
        Player.RunGameLoop(this);
    }

    private void OnPlayAgainClick(object? sender, RoutedEventArgs e)
    {
        WinOrLose.IsVisible = false;
        RPS.IsVisible = true;
        Input.IsVisible = true;
        MainMenu.IsVisible = true;
        
        
    }



    class Program
    {
        [STAThread]
        public static void Main(string[] args) => BuildAvaloniaApp()
            .StartWithClassicDesktopLifetime(args);

        public static AppBuilder BuildAvaloniaApp()
            => AppBuilder.Configure<App>()
                .UsePlatformDetect()
#if DEBUG
            .WithDeveloperTools()
#endif
                .WithInterFont()
                .LogToTrace();
    }

    // Game Logic
    public class Player
    {
        [DllImport("randomutilsincludes.dll", CallingConvention = CallingConvention.Cdecl)]
        public static extern int PlayRPSGame(int player, out int aiMove);


        public static void RunGameLoop(MainWindow window)
        {

            int PlayerChoice = window.Player_choice;
            ;

            try
            {
                int Result = PlayRPSGame(PlayerChoice, out int AIChoice);

                if (Result == (int)Engine.Result.Tie)
                {
                    window.WIN_LOSE.Content = "You Tied";
                    window.Ai_Result.Content = $"Ai Picked: {(String)Enum.GetName(typeof(Engine.Choice), AIChoice)}";
                }
                else if (Result == (int)Engine.Result.Win)
                {
                    window.WIN_LOSE.Content = "You Won!";
                    window.Ai_Result.Content = $"Ai Picked: {(String)Enum.GetName(typeof(Engine.Choice), AIChoice)}";
                }
                else if (Result == (int)Engine.Result.Lose)
                {
                    window.WIN_LOSE.Content = "You Lost!";
                    window.Ai_Result.Content = $"Ai Picked: {(String)Enum.GetName(typeof(Engine.Choice), AIChoice)}";
                }
            }
            catch (Exception ex)
            {
                string dllPath = System.IO.Path.Combine(AppContext.BaseDirectory, "randomutilsincludes.dll");
                long fileSize = System.IO.File.Exists(dllPath) ? new System.IO.FileInfo(dllPath).Length : -1;
                window.WIN_LOSE.Content = $"App={RuntimeInformation.ProcessArchitecture} | DLL Size={fileSize} bytes\n{ex.GetType().Name}: {ex.Message}";
            }




            // Code For Console

            /* Console.Write("Item: ");
             string player = Console.ReadLine()?.Trim();
             string[] rpslist = { "Paper", "Rock", "Scissors" };


             // Returns 1 because lists start counting at 0
             int index = Array.IndexOf(rpslist, player);
             int aimove = 0;
             if (index >= 0)
             {
                 int result = PlayGame(index, out aimove);
                 //Console.WriteLine(result);
                 continue;
             }
             else
             {
                 Console.WriteLine("Choice not found!");
             } */
        }
    }
}
