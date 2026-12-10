#include "../../includes/Commands.hpp"
#include "NetworkData.hpp"

// Should we include the remaining err_codes? https://modern.ircdocs.horse/#pass-message and possiblity to cange serv Passwrd
void	Commands::Pass(Client& client, const std::string passwrd, const std::string servPasswrd) {
	if (client.getIsConnected())
	{
		//msg deja enregistree
		return;
	}
	if (servPasswrd == passwrd)
	{
		client.setStatePasswrd(true);
		// ft_send(client.getFd(), WELCOME); //todo msg goodpsswrd
		return;
	}
	client.setStatePasswrd(false);
	client.setIsConnected(false);
	ft_send(client.getFd(), ERR_PASSWDMISMATCH(client));
}
